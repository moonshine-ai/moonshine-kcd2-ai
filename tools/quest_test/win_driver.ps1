param(
    [Parameter(Mandatory = $true)][string]$LogPath,
    [Parameter(Mandatory = $true)][string]$PlanPath,
    [Parameter(Mandatory = $true)][string]$OutDir,
    [Parameter(Mandatory = $true)][string]$AckDir,
    [string]$RunId = "default",
    [switch]$CompileCheckOnly
)

$ErrorActionPreference = 'Continue'
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
New-Item -ItemType Directory -Force -Path $AckDir | Out-Null

# Load WinRT assemblies for built-in Windows.Media.Ocr.OcrEngine
Add-Type -AssemblyName System.Runtime.WindowsRuntime
$null = [Windows.Storage.StorageFile, Windows.Storage, ContentType = WindowsRuntime]
$null = [Windows.Storage.Streams.InMemoryRandomAccessStream, Windows.Storage.Streams, ContentType = WindowsRuntime]
$null = [Windows.Graphics.Imaging.BitmapDecoder, Windows.Graphics, ContentType = WindowsRuntime]
$null = [Windows.Media.Ocr.OcrEngine, Windows.Foundation, ContentType = WindowsRuntime]

# PowerShell helper invoked from C# or run via delegate for fast cropped WinRT OCR (avoids .NET 4 WinRT .winmd reference boilerplate in csc.exe)
$asTaskGeneric = ([System.WindowsRuntimeSystemExtensions].GetMethods() | Where-Object {
    $_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1'
})[0]

function Await-WinRt($WinRtTask, $ResultType) {
    $asTask = $asTaskGeneric.MakeGenericMethod($ResultType)
    $netTask = $asTask.Invoke($null, @($WinRtTask))
    $netTask.Wait(-1) | Out-Null
    return $netTask.Result
}

$script:OcrEngine = [Windows.Media.Ocr.OcrEngine]::TryCreateFromUserProfileLanguages()
if (-not $script:OcrEngine) {
    $lang = New-Object Windows.Globalization.Language("en-US")
    $script:OcrEngine = [Windows.Media.Ocr.OcrEngine]::TryCreateFromLanguage($lang)
}

# Define OcrCropFn delegate block (bound to [MoonshineQuestTest.OcrCropFn] after Add-Type)
$OcrCropScript = {
    param([byte[]]$pngBytes)
    try {
        $ms = New-Object System.IO.MemoryStream(,$pngBytes)
        $ras = [System.IO.WindowsRuntimeStreamExtensions]::AsRandomAccessStream($ms)
        $dec = Await-WinRt ([Windows.Graphics.Imaging.BitmapDecoder]::CreateAsync($ras)) ([Windows.Graphics.Imaging.BitmapDecoder])
        $sbmp = Await-WinRt ($dec.GetSoftwareBitmapAsync()) ([Windows.Graphics.Imaging.SoftwareBitmap])
        $res = Await-WinRt ($script:OcrEngine.RecognizeAsync($sbmp)) ([Windows.Media.Ocr.OcrResult])
        # WinRT OcrEngine deskews images when background edges/poles look tilted (TextAngle in degrees CW around image center)
        # and reports Word.BoundingRect in the rotated frame! Un-rotate back to true bitmap pixels so 4K gold-banner Y never shifts.
        $angDeg = if ($null -ne $res.TextAngle) { [double]$res.TextAngle } else { 0.0 }
        $hasRot = ([Math]::Abs($angDeg) -gt 0.05)
        $rad = $angDeg * [Math]::PI / 180.0
        $cosA = [Math]::Cos($rad); $sinA = [Math]::Sin($rad)
        $imgCx = $sbmp.PixelWidth * 0.5; $imgCy = $sbmp.PixelHeight * 0.5
        $sb = New-Object System.Text.StringBuilder
        foreach ($ln in $res.Lines) {
            $minX = 99999.0; $minY = 99999.0; $maxX = 0.0; $maxY = 0.0
            foreach ($w in $ln.Words) {
                $r = $w.BoundingRect
                if ($hasRot) {
                    $wcX = ($r.X + $r.Width * 0.5) - $imgCx
                    $wcY = ($r.Y + $r.Height * 0.5) - $imgCy
                    $uX = $imgCx + ($wcX * $cosA - $wcY * $sinA)
                    $uY = $imgCy + ($wcX * $sinA + $wcY * $cosA)
                    $rx0 = $uX - $r.Width * 0.5; $ry0 = $uY - $r.Height * 0.5
                    $rx1 = $uX + $r.Width * 0.5; $ry1 = $uY + $r.Height * 0.5
                } else {
                    $rx0 = $r.X; $ry0 = $r.Y; $rx1 = $r.X + $r.Width; $ry1 = $r.Y + $r.Height
                }
                if ($rx0 -lt $minX) { $minX = $rx0 }
                if ($ry0 -lt $minY) { $minY = $ry0 }
                if ($rx1 -gt $maxX) { $maxX = $rx1 }
                if ($ry1 -gt $maxY) { $maxY = $ry1 }
            }
            $ww = [Math]::Max(1.0, $maxX - $minX)
            $hh = [Math]::Max(1.0, $maxY - $minY)
            $clean = ($ln.Text -replace "[\r\n\t]+", " ").Trim()
            [void]$sb.AppendFormat([System.Globalization.CultureInfo]::InvariantCulture, "{0:F1}`t{1:F1}`t{2:F1}`t{3:F1}`t{4}`n", $minX, $minY, $ww, $hh, $clean)
        }
        $ras.Dispose()
        $ms.Dispose()
        return $sb.ToString()
    } catch {
        return "ERR`t0`t0`t0`t" + $_.Exception.Message
    }
}

$cs = @'
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Imaging;
using System.Globalization;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using System.Web.Script.Serialization;
using System.Windows.Forms;

namespace MoonshineQuestTest {
    public delegate string OcrCropFn(byte[] pngBytes);
    public static class Native {
        [DllImport("kernel32.dll")] public static extern IntPtr GetConsoleWindow();
        [DllImport("kernel32.dll")] public static extern uint SetThreadExecutionState(uint esFlags);
        [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr hWnd, int nCmdShow);
        [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr hWnd);
        [DllImport("user32.dll")] public static extern bool IsWindow(IntPtr hWnd);
        [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr hWnd);
        [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
        [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();

        private static IntPtr _cachedGameHwnd = IntPtr.Zero;

        [StructLayout(LayoutKind.Sequential)]
        public struct KEYBDINPUT {
            public ushort wVk; public ushort wScan; public uint dwFlags; public uint time; public IntPtr dwExtraInfo;
        }
        [StructLayout(LayoutKind.Sequential)]
        public struct MOUSEINPUT {
            public int dx; public int dy; public uint mouseData; public uint dwFlags; public uint time; public IntPtr dwExtraInfo;
        }
        [StructLayout(LayoutKind.Explicit)]
        public struct INPUTUNION {
            [FieldOffset(0)] public MOUSEINPUT mi;
            [FieldOffset(0)] public KEYBDINPUT ki;
            [FieldOffset(0)] public long pad1; [FieldOffset(8)] public long pad2;
            [FieldOffset(16)] public long pad3; [FieldOffset(24)] public long pad4;
        }
        [StructLayout(LayoutKind.Sequential)]
        public struct INPUT { public uint type; public INPUTUNION u; }

        [DllImport("user32.dll", SetLastError = true)]
        public static extern uint SendInput(uint nInputs, INPUT[] pInputs, int cbSize);

        public static uint KeyScan(ushort scan, bool extended, bool keyUp) {
            INPUT[] inp = new INPUT[1];
            inp[0].type = 1;
            inp[0].u.ki.wScan = scan;
            inp[0].u.ki.dwFlags = 0x0008u | (extended ? 0x0001u : 0u) | (keyUp ? 0x0002u : 0u);
            return SendInput(1, inp, Marshal.SizeOf(typeof(INPUT)));
        }

        public static uint MouseMoveRel(int dx, int dy) {
            INPUT[] inp = new INPUT[1];
            inp[0].type = 0;
            inp[0].u.mi.dx = dx;
            inp[0].u.mi.dy = dy;
            inp[0].u.mi.dwFlags = 0x0001u;
            return SendInput(1, inp, Marshal.SizeOf(typeof(INPUT)));
        }

        public static void MouseLeftClick() {
            INPUT[] inp = new INPUT[2];
            inp[0].type = 0; inp[0].u.mi.dwFlags = 0x0002u;
            inp[1].type = 0; inp[1].u.mi.dwFlags = 0x0004u;
            SendInput(2, inp, Marshal.SizeOf(typeof(INPUT)));
        }

        public static void MouseWheel(int delta) {
            INPUT[] inp = new INPUT[1];
            inp[0].type = 0;
            inp[0].u.mi.mouseData = unchecked((uint)delta);
            inp[0].u.mi.dwFlags = 0x0800u;
            SendInput(1, inp, Marshal.SizeOf(typeof(INPUT)));
        }

        public static void MouseLeftDrag(int totalDx, int totalDy) {
            INPUT[] down = new INPUT[1];
            down[0].type = 0; down[0].u.mi.dwFlags = 0x0002u;
            SendInput(1, down, Marshal.SizeOf(typeof(INPUT)));
            Thread.Sleep(35);
            int sx = 0, sy = 0, steps = 8;
            for (int i = 1; i <= steps; i++) {
                int nx = (int)Math.Round(totalDx * (i / (double)steps));
                int ny = (int)Math.Round(totalDy * (i / (double)steps));
                MouseMoveRel(nx - sx, ny - sy);
                sx = nx; sy = ny;
                Thread.Sleep(16);
            }
            Thread.Sleep(35);
            INPUT[] up = new INPUT[1];
            up[0].type = 0; up[0].u.mi.dwFlags = 0x0004u;
            SendInput(1, up, Marshal.SizeOf(typeof(INPUT)));
        }

        public static void EnsureGameForeground() {
            IntPtr fg = GetForegroundWindow();
            if (_cachedGameHwnd != IntPtr.Zero && fg == _cachedGameHwnd && IsWindow(_cachedGameHwnd)) {
                return;
            }
            foreach (Process p in Process.GetProcessesByName("KingdomCome")) {
                if (p.MainWindowHandle != IntPtr.Zero) {
                    _cachedGameHwnd = p.MainWindowHandle;
                    if (fg != p.MainWindowHandle) {
                        // Never call ShowWindow(SW_RESTORE=9) unless minimized -- SW_RESTORE on a fullscreen borderless window pauses FMOD audio!
                        if (IsIconic(p.MainWindowHandle)) {
                            ShowWindow(p.MainWindowHandle, 9);
                        }
                        SetForegroundWindow(p.MainWindowHandle);
                        Thread.Sleep(60);
                    }
                    break;
                }
            }
        }
    }

    // Continuous WASAPI Loopback capture with thread-safe slice extraction + live RMS meter
    public class WasapiLoopback {
        [ComImport, Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")]
        private class MMDeviceEnumeratorComObject { }

        [ComImport, Guid("A95664D2-9614-4F35-A746-DE8DB63617E6"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        private interface IMMDeviceEnumerator {
            int EnumAudioEndpoints(int dataFlow, int dwStateMask, out IntPtr ppDevices);
            int GetDefaultAudioEndpoint(int dataFlow, int role, out IMMDevice ppEndpoint);
        }

        [ComImport, Guid("D666063F-1587-4E43-81F1-B948E807363F"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        private interface IMMDevice {
            int Activate([In] ref Guid iid, int dwClsCtx, IntPtr pActivationParams, [MarshalAs(UnmanagedType.IUnknown)] out object ppInterface);
        }

        [ComImport, Guid("1CB9AD4C-DBFA-4c32-B178-C2F568A703B2"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        private interface IAudioClient {
            int Initialize(int ShareMode, uint StreamFlags, long hnsBufferDuration, long hnsPeriodicity, IntPtr pFormat, IntPtr AudioSessionGuid);
            int GetBufferSize(out uint pNumBufferFrames);
            int GetStreamLatency(out long phnsLatency);
            int GetCurrentPadding(out uint pNumPaddingFrames);
            int IsFormatSupported(int ShareMode, IntPtr pFormat, out IntPtr ppClosestMatch);
            int GetMixFormat(out IntPtr ppDeviceFormat);
            int GetDevicePeriod(out long phnsDefaultDevicePeriod, out long phnsMinimumDevicePeriod);
            int Start(); int Stop(); int Reset();
            int SetEventHandle(IntPtr eventHandle);
            int GetService([In] ref Guid riid, [MarshalAs(UnmanagedType.IUnknown)] out object ppv);
        }

        [ComImport, Guid("C8ADBD64-E71E-48a0-A4DE-185C395CD317"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        private interface IAudioCaptureClient {
            int GetBuffer(out IntPtr ppData, out uint pNumFramesToRead, out uint pdwFlags, out ulong pu64DevicePosition, out ulong pu64QPCPosition);
            int ReleaseBuffer(uint NumFramesRead);
            int GetNextPacketSize(out uint pNumFramesInNextPacket);
        }

        private readonly object _lock = new object();
        private List<float> _mono = new List<float>(48000 * 120);
        private int _srcRate = 48000;
        private volatile bool _running;
        private Thread _thread;
        public string LastError = "";

        public void Start() {
            if (_running) return;
            lock (_lock) { _mono.Clear(); }
            _running = true;
            _thread = new Thread(Loop) { IsBackground = true };
            _thread.SetApartmentState(ApartmentState.MTA);
            _thread.Start();
        }

        public void Stop() {
            _running = false;
            if (_thread != null) { _thread.Join(2000); _thread = null; }
        }

        public int CurrentSampleIndex {
            get { lock (_lock) { return _mono.Count; } }
        }

        public double RecentRms(double windowSec) {
            lock (_lock) {
                int n = _mono.Count;
                int take = Math.Min(n, Math.Max(1, (int)(_srcRate * windowSec)));
                if (take <= 0) return 0.0;
                double sumSq = 0.0;
                for (int i = n - take; i < n; i++) {
                    double v = _mono[i];
                    sumSq += v * v;
                }
                return Math.Sqrt(sumSq / take);
            }
        }

        public Dictionary<string, object> SaveSlice16k(int startSample, string wavPath) {
            float[] slice;
            int sr;
            lock (_lock) {
                sr = _srcRate;
                int s = Math.Max(0, Math.Min(startSample, _mono.Count));
                int len = _mono.Count - s;
                slice = new float[len];
                if (len > 0) _mono.CopyTo(s, slice, 0, len);
            }
            var meta = new Dictionary<string, object>();
            if (slice.Length == 0) {
                meta["duration_sec"] = 0.0; meta["rms"] = 0.0; meta["peak"] = 0.0;
                return meta;
            }
            int dstRate = 16000;
            double ratio = (double)sr / dstRate;
            int nDst = Math.Max(1, (int)(slice.Length / ratio));
            short[] pcm16 = new short[nDst];
            double sumSq = 0.0;
            float peak = 0f;
            for (int i = 0; i < nDst; i++) {
                double pos = i * ratio;
                int idx = (int)pos;
                double frac = pos - idx;
                float a = slice[Math.Min(idx, slice.Length - 1)];
                float b = slice[Math.Min(idx + 1, slice.Length - 1)];
                float v = (float)(a * (1.0 - frac) + b * frac);
                if (Math.Abs(v) > peak) peak = Math.Abs(v);
                sumSq += v * v;
                pcm16[i] = (short)Math.Round(Math.Max(-1f, Math.Min(1f, v)) * 32767.0);
            }
            double rms = Math.Sqrt(sumSq / nDst);
            using (var fs = new FileStream(wavPath, FileMode.Create, FileAccess.Write))
            using (var bw = new BinaryWriter(fs)) {
                int dataBytes = nDst * 2;
                bw.Write(Encoding.ASCII.GetBytes("RIFF"));
                bw.Write(36 + dataBytes);
                bw.Write(Encoding.ASCII.GetBytes("WAVEfmt "));
                bw.Write(16); bw.Write((short)1); bw.Write((short)1);
                bw.Write(dstRate); bw.Write(dstRate * 2);
                bw.Write((short)2); bw.Write((short)16);
                bw.Write(Encoding.ASCII.GetBytes("data"));
                bw.Write(dataBytes);
                foreach (short s in pcm16) bw.Write(s);
            }
            meta["duration_sec"] = Math.Round(nDst / 16000.0, 3);
            meta["rms"] = Math.Round(rms, 5);
            meta["peak"] = Math.Round(peak, 5);
            return meta;
        }

        private void Loop() {
            try {
                var enumerator = (IMMDeviceEnumerator)(new MMDeviceEnumeratorComObject());
                IMMDevice device;
                if (enumerator.GetDefaultAudioEndpoint(0, 0, out device) != 0 || device == null) return;
                Guid iidClient = new Guid("1CB9AD4C-DBFA-4c32-B178-C2F568A703B2");
                object oClient;
                if (device.Activate(ref iidClient, 23, IntPtr.Zero, out oClient) != 0 || oClient == null) return;
                var client = (IAudioClient)oClient;
                IntPtr pwfx;
                if (client.GetMixFormat(out pwfx) != 0 || pwfx == IntPtr.Zero) return;
                ushort tag = (ushort)Marshal.ReadInt16(pwfx, 0);
                ushort ch = (ushort)Marshal.ReadInt16(pwfx, 2);
                int rate = Marshal.ReadInt32(pwfx, 4);
                ushort bits = (ushort)Marshal.ReadInt16(pwfx, 14);
                bool isFloat = (tag == 3) || (tag == 0xFFFE && Marshal.ReadInt32(pwfx, 24) == 3);
                lock (_lock) { _srcRate = rate; }

                if (client.Initialize(0, 0x00020000u, 10000000L, 0, pwfx, IntPtr.Zero) != 0) return;
                Guid iidCap = new Guid("C8ADBD64-E71E-48a0-A4DE-185C395CD317");
                object oCap;
                if (client.GetService(ref iidCap, out oCap) != 0 || oCap == null) return;
                var cap = (IAudioCaptureClient)oCap;
                var wallSw = Stopwatch.StartNew();
                DateTime lastPktUtc = DateTime.UtcNow;
                client.Start();
                while (_running) {
                    uint pkt = 0;
                    cap.GetNextPacketSize(out pkt);
                    if (pkt == 0) {
                        // Only pad zeros during genuine silence (>180ms with zero WASAPI packets), NEVER during normal 10-20ms mix jitter!
                        Thread.Sleep(8);
                        cap.GetNextPacketSize(out pkt);
                        if (pkt == 0) {
                            if ((DateTime.UtcNow - lastPktUtc).TotalMilliseconds > 180.0) {
                                lock (_lock) {
                                    long wantSamples = (long)(wallSw.Elapsed.TotalSeconds * rate);
                                    int missing = (int)Math.Min(rate / 20, Math.Max(0L, wantSamples - _mono.Count));
                                    for (int i = 0; i < missing; i++) _mono.Add(0f);
                                }
                            }
                            continue;
                        }
                    }
                    lastPktUtc = DateTime.UtcNow;
                    while (pkt > 0 && _running) {
                        IntPtr pData; uint frames, flags; ulong dp, qp;
                        if (cap.GetBuffer(out pData, out frames, out flags, out dp, out qp) != 0) break;
                        bool silent = (flags & 0x2u) != 0 || pData == IntPtr.Zero;
                        if (silent) {
                            lock (_lock) { for (uint i = 0; i < frames; i++) _mono.Add(0f); }
                        } else if (isFloat && bits == 32) {
                            float[] tmp = new float[frames * ch];
                            Marshal.Copy(pData, tmp, 0, tmp.Length);
                            lock (_lock) {
                                for (uint i = 0; i < frames; i++) {
                                    float s = 0f;
                                    for (int c = 0; c < ch; c++) s += tmp[i * ch + c];
                                    _mono.Add(s / ch);
                                }
                            }
                        } else if (bits == 16) {
                            short[] tmp = new short[frames * ch];
                            Marshal.Copy(pData, tmp, 0, tmp.Length);
                            lock (_lock) {
                                for (uint i = 0; i < frames; i++) {
                                    float s = 0f;
                                    for (int c = 0; c < ch; c++) s += tmp[i * ch + c] / 32768f;
                                    _mono.Add(s / ch);
                                }
                            }
                        }
                        cap.ReleaseBuffer(frames);
                        cap.GetNextPacketSize(out pkt);
                    }
                }
                client.Stop();
            } catch (Exception ex) { LastError = ex.ToString(); }
        }
    }

    public class OcrLineBox {
        public double X, Y, W, H;
        public string Text;
        public bool IsGoldHighlighted;
        public double MeanR, MeanG, MeanB, GoldScore;
    }

    public class Driver {
        private static readonly Dictionary<string, Tuple<ushort, bool>> Scans = new Dictionary<string, Tuple<ushort, bool>> {
            { "w", Tuple.Create((ushort)0x11, false) },
            { "a", Tuple.Create((ushort)0x1E, false) },
            { "s", Tuple.Create((ushort)0x1F, false) },
            { "d", Tuple.Create((ushort)0x20, false) },
            { "lshift", Tuple.Create((ushort)0x2A, false) },
            { "space", Tuple.Create((ushort)0x39, false) },
            { "e", Tuple.Create((ushort)0x12, false) },
            { "x", Tuple.Create((ushort)0x2D, false) },
            { "m", Tuple.Create((ushort)0x32, false) },
            { "i", Tuple.Create((ushort)0x17, false) },
            { "j", Tuple.Create((ushort)0x24, false) },
            { "t", Tuple.Create((ushort)0x14, false) },
            { "lalt", Tuple.Create((ushort)0x38, false) },
            { "enter", Tuple.Create((ushort)0x1C, false) },
            { "escape", Tuple.Create((ushort)0x01, false) },
            { "1", Tuple.Create((ushort)0x02, false) },
            { "2", Tuple.Create((ushort)0x03, false) },
            { "up", Tuple.Create((ushort)0x48, true) },
            { "down", Tuple.Create((ushort)0x50, true) },
            { "f9", Tuple.Create((ushort)0x43, false) },
        };

        private string _logPath, _outDir, _ackDir, _runId, _cmdPrefix;
        private OcrCropFn _ocrCrop;
        private Dictionary<string, object> _plan;
        private ArrayListWrapper _steps;
        private WasapiLoopback _audio = new WasapiLoopback();
        private JavaScriptSerializer _json = new JavaScriptSerializer() { MaxJsonLength = 67108864 };
        private static readonly UTF8Encoding Utf8NoBom = new UTF8Encoding(false);
        private Stopwatch _runSw = Stopwatch.StartNew();

        private double _countsPerRadYaw = 382.4;
        private double _countsPerRadPitch = 382.4;

        // Steer state
        private bool _steering = false;
        private double _stopDist = 2.1;
        private DateTime _steerDeadline = DateTime.MinValue;
        private bool _wHeld = false, _shiftHeld = false;
        private double _lastCheckX = 0, _lastCheckY = 0, _lastCheckZ = 0;
        private double _prevYawErr = 0.0, _prevPitchErr = 0.0;
        private DateTime _lastSteerApply = DateTime.MinValue;
        private DateTime _lastProgressTime = DateTime.Now;
        private DateTime _lastDoorTap = DateTime.MinValue;
        private int _unstickToggle = 0;

        // Simulated Map Fast Travel state
        private bool _mapFtActive = false;
        private double _mapDestX = 0, _mapDestY = 0;
        private DateTime _mapDeadline = DateTime.MinValue;
        private int _mapStepIdx = -1;
        private int _mapSpiralIdx = 0;
        private DateTime _lastMapMove = DateTime.MinValue;

        // Video frame-burst fallback if ShadowPlay makes no MP4
        private volatile bool _burstVideoActive = false;
        private Thread _burstThread = null;
        private string _burstDir = "";
        private int _videoAudioStartSample = 0;
        private int _preTalkSampleStart = -1;
        private int _preTalkSampleStep = -1;

        private class ArrayListWrapper {
            private System.Collections.ArrayList _list;
            public ArrayListWrapper(object o) { _list = o as System.Collections.ArrayList; }
            public int Count { get { return _list != null ? _list.Count : 0; } }
            public Dictionary<string, object> Get(int idx) {
                if (_list == null || idx < 0 || idx >= _list.Count) return null;
                return _list[idx] as Dictionary<string, object>;
            }
        }

        public Driver(string logPath, string planPath, string outDir, string ackDir, string runId, OcrCropFn ocrCrop) {
            _logPath = logPath; _outDir = outDir; _ackDir = ackDir; _ocrCrop = ocrCrop;
            _runId = string.IsNullOrEmpty(runId) ? "default" : runId;
            _cmdPrefix = "BRIDGE qtest " + _runId + " ";
            string rawPlan = File.ReadAllText(planPath, Encoding.UTF8);
            _plan = _json.Deserialize<Dictionary<string, object>>(rawPlan);
            _steps = new ArrayListWrapper(_plan.ContainsKey("steps") ? _plan["steps"] : null);
        }

        private void Log(string msg) {
            string line = string.Format(CultureInfo.InvariantCulture, "[{0,8:F2}s] {1}\r\n", _runSw.Elapsed.TotalSeconds, msg);
            File.AppendAllText(Path.Combine(_outDir, "driver.log"), line);
        }

        private void EmitEvent(string kind, Dictionary<string, object> payload) {
            payload["t_sec"] = Math.Round(_runSw.Elapsed.TotalSeconds, 3);
            payload["event"] = kind;
            File.AppendAllText(Path.Combine(_outDir, "events.jsonl"), _json.Serialize(payload) + "\n", Utf8NoBom);
        }

        private void WriteAck(string name, string content) {
            string tmp = Path.Combine(_ackDir, name + ".tmp");
            string dst = Path.Combine(_ackDir, name + ".txt");
            if (File.Exists(dst)) File.Delete(dst);
            File.WriteAllText(tmp, content, Utf8NoBom);
            File.Move(tmp, dst);
        }

        private void ReleaseMoveKeys() {
            if (_shiftHeld) { Native.KeyScan(0x2A, false, true); _shiftHeld = false; }
            if (_wHeld) { Native.KeyScan(0x11, false, true); _wHeld = false; }
        }

        private void Tap(string key, int holdMs = 70) {
            key = key.ToLowerInvariant();
            if (!Scans.ContainsKey(key)) return;
            Native.EnsureGameForeground();
            var sc = Scans[key];
            Native.KeyScan(sc.Item1, sc.Item2, false);
            Thread.Sleep(Math.Max(25, holdMs));
            Native.KeyScan(sc.Item1, sc.Item2, true);
            Log("Tap " + key + " (" + holdMs + "ms)");
        }

        private void SmoothMouse(int totalDx, int totalDy, int steps = 8, int stepMs = 14) {
            Native.EnsureGameForeground();
            int sx = 0, sy = 0;
            for (int i = 1; i <= steps; i++) {
                int tx = (int)Math.Round((double)totalDx * i / steps);
                int ty = (int)Math.Round((double)totalDy * i / steps);
                Native.MouseMoveRel(tx - sx, ty - sy);
                sx = tx; sy = ty;
                Thread.Sleep(stepMs);
            }
        }

        private Bitmap CaptureDesktop() {
            Rectangle b = SystemInformation.VirtualScreen;
            var bmp = new Bitmap(b.Width, b.Height, PixelFormat.Format24bppRgb);
            using (var g = Graphics.FromImage(bmp)) {
                g.CopyFromScreen(b.Left, b.Top, 0, 0, bmp.Size);
            }
            return bmp;
        }

        private static double ComputeBoxGoldScore(Bitmap full, int cropX0, int cropY0, OcrLineBox box) {
            double uiScale = Math.Max(0.75, full.Height / 1600.0);
            int sx0 = Math.Max(0, cropX0 + (int)(box.X - 16 * uiScale));
            int sy0 = Math.Max(0, cropY0 + (int)(box.Y - 4 * uiScale));
            int sx1 = Math.Min(full.Width - 1, cropX0 + (int)(box.X + box.W + 24 * uiScale));
            int sy1 = Math.Min(full.Height - 1, cropY0 + (int)(box.Y + box.H + 4 * uiScale));
            double cnt = 0, goldCnt = 0, rS = 0, gS = 0, bS = 0;
            int stepY = Math.Max(2, (int)Math.Round(3 * uiScale));
            int stepX = Math.Max(4, (int)Math.Round(5 * uiScale));
            for (int py = sy0; py <= sy1; py += stepY) {
                for (int px = sx0; px <= sx1; px += stepX) {
                    Color c = full.GetPixel(px, py);
                    cnt += 1;
                    rS += c.R; gS += c.G; bS += c.B;
                    if (c.R >= 180 && c.G >= 160 && c.B >= 65 && c.B <= 190 && (c.R - c.B) >= 38 && (c.G - c.B) >= 24) {
                        goldCnt += 1;
                    }
                }
            }
            if (cnt <= 0) return 0.0;
            box.MeanR = rS / cnt; box.MeanG = gS / cnt; box.MeanB = bS / cnt;
            return 100.0 * goldCnt / cnt;
        }

        private List<OcrLineBox> RunOcrOnRegion(Bitmap full, double rx, double ry, double rw, double rh, bool detectGold) {
            var res = new List<OcrLineBox>();
            int x0 = Math.Max(0, (int)Math.Round(full.Width * rx));
            int y0 = Math.Max(0, (int)Math.Round(full.Height * ry));
            int w = Math.Min(full.Width - x0, Math.Max(16, (int)Math.Round(full.Width * rw)));
            int h = Math.Min(full.Height - y0, Math.Max(16, (int)Math.Round(full.Height * rh)));

            // WinRT OcrEngine silently downscales images wider than ~3000px and reports BoundingRect in the
            // downscaled space! Cap OCR bitmap width at 1920px @ 96 DPI and rescale coordinates back to native crop pixels.
            double ocrScale = (w > 1920) ? (1920.0 / w) : 1.0;
            int ocrW = Math.Max(16, (int)Math.Round(w * ocrScale));
            int ocrH = Math.Max(16, (int)Math.Round(h * ocrScale));
            double invScale = 1.0 / ocrScale;

            using (var crop = new Bitmap(ocrW, ocrH, PixelFormat.Format24bppRgb)) {
                crop.SetResolution(96.0f, 96.0f);
                using (var gCrop = Graphics.FromImage(crop)) {
                    gCrop.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.Bilinear;
                    gCrop.DrawImage(full, new Rectangle(0, 0, ocrW, ocrH), new Rectangle(x0, y0, w, h), GraphicsUnit.Pixel);
                }
                byte[] pngBytes;
                using (var ms = new MemoryStream()) {
                    crop.Save(ms, ImageFormat.Png);
                    pngBytes = ms.ToArray();
                }
                string raw = _ocrCrop(pngBytes);
                if (string.IsNullOrEmpty(raw)) return res;
                var ic = CultureInfo.InvariantCulture;
                foreach (string ln in raw.Split(new char[] { '\n' }, StringSplitOptions.RemoveEmptyEntries)) {
                    string[] parts = ln.Split('\t');
                    if (parts[0] == "ERR" || parts.Length < 5) continue;
                    var box = new OcrLineBox {
                        X = double.Parse(parts[0], ic) * invScale,
                        Y = double.Parse(parts[1], ic) * invScale,
                        W = double.Parse(parts[2], ic) * invScale,
                        H = double.Parse(parts[3], ic) * invScale,
                        Text = parts[4].Trim()
                    };
                    if (string.IsNullOrEmpty(box.Text)) continue;
                    if (detectGold) {
                        box.GoldScore = ComputeBoxGoldScore(full, x0, y0, box);
                        box.IsGoldHighlighted = (box.GoldScore >= 28.0);
                    }
                    res.Add(box);
                }
            }
            res.Sort((a, b) => a.Y.CompareTo(b.Y));
            return res;
        }

        private static string NormWords(string s) {
            if (string.IsNullOrEmpty(s)) return "";
            s = Regex.Replace(s.ToLowerInvariant(), @"[^\p{L}\p{N}\s]", " ");
            return Regex.Replace(s, @"\s+", " ").Trim();
        }

        private static double WordOverlapScore(string expected, string candidate) {
            string ne = NormWords(expected), nc = NormWords(candidate);
            if (ne.Length == 0 || nc.Length == 0) return 0.0;
            if (ne == nc || nc.Contains(ne) || ne.Contains(nc)) {
                double lenRatio = (double)Math.Min(ne.Length, nc.Length) / Math.Max(ne.Length, nc.Length);
                if (lenRatio > 0.65) return 0.95;
            }
            string[] ew = ne.Split(' ');
            string[] cw = nc.Split(' ');
            var cset = new HashSet<string>(cw);
            int hits = 0;
            foreach (string w in ew) {
                if (cset.Contains(w)) hits++;
            }
            double recall = (double)hits / ew.Length;
            double prec = (double)hits / cw.Length;
            return (recall + prec > 0) ? (2.0 * recall * prec / (recall + prec)) : 0.0;
        }

        // Merge horizontal fragments on the same Y line first, then merge multi-line wrapped choice prompts!
        public List<OcrLineBox> GroupMenuOptions(List<OcrLineBox> rawLines, double cropWidth) {
            // KCD2 renders all choices of a menu in a single column on EITHER the left half (< 0.46W) OR the right half (> 0.54W).
            // Determine the active column side first so stray OCR noise on NPC gold brocade / sunlit walls on the opposite side is ignored!
            double leftWeight = 0.0, rightWeight = 0.0;
            foreach (var rb in rawLines) {
                string cl = Regex.Replace(rb.Text, @"^[\+\*\•\-\✦\♦\·]+\s*|\s*[\+\*\•\-\✦\♦\·]+$", "").Trim();
                if (cl.Length <= 1) continue;
                double cx = rb.X + rb.W * 0.5;
                double wt = cl.Length + (rb.IsGoldHighlighted ? 40.0 : 0.0);
                if (cx < cropWidth * 0.48) leftWeight += wt;
                else if (cx > cropWidth * 0.52) rightWeight += wt;
            }
            bool menuOnLeft = (leftWeight >= rightWeight);

            // Pass 1: Merge side-by-side fragments split across the same horizontal text line
            var lineMerged = new List<OcrLineBox>();
            foreach (var b in rawLines) {
                string cleaned = Regex.Replace(b.Text, @"^[\+\*\•\-\✦\♦\·]+\s*|\s*[\+\*\•\-\✦\♦\·]+$", "").Trim();
                if (string.IsNullOrEmpty(cleaned) || cleaned.Length <= 1) continue;
                double cxB = b.X + b.W * 0.5;
                if (leftWeight + rightWeight > 0) {
                    if (menuOnLeft && b.X > cropWidth * 0.48) continue;
                    if (!menuOnLeft && (b.X + b.W) < cropWidth * 0.52) continue;
                }
                b.Text = cleaned;

                bool joinedSameLine = false;
                for (int i = 0; i < lineMerged.Count; i++) {
                    var ex = lineMerged[i];
                    double cyA = ex.Y + ex.H * 0.5;
                    double cyB = b.Y + b.H * 0.5;
                    double overlapY = Math.Min(ex.Y + ex.H, b.Y + b.H) - Math.Max(ex.Y, b.Y);
                    double minH = Math.Max(1.0, Math.Min(ex.H, b.H));
                    double horizGap = Math.Max(0.0, Math.Max(b.X - (ex.X + ex.W), ex.X - (b.X + b.W)));
                    // Require horizontal adjacency so opposite-side noise can never fuse onto a menu row!
                    if (horizGap < Math.Max(48.0, minH * 2.5)
                        && (overlapY > 0.20 * minH || Math.Abs(cyA - cyB) < Math.Max(ex.H, b.H) * 0.55)) {
                        if (b.X < ex.X) ex.Text = b.Text + " " + ex.Text;
                        else ex.Text = ex.Text + " " + b.Text;
                        double aEx = Math.Max(1.0, ex.W * ex.H);
                        double aB = Math.Max(1.0, b.W * b.H);
                        ex.GoldScore = (ex.GoldScore * aEx + b.GoldScore * aB) / (aEx + aB);
                        double minX = Math.Min(ex.X, b.X);
                        double maxR = Math.Max(ex.X + ex.W, b.X + b.W);
                        double minY = Math.Min(ex.Y, b.Y);
                        double maxB = Math.Max(ex.Y + ex.H, b.Y + b.H);
                        ex.X = minX; ex.W = maxR - minX;
                        ex.Y = minY; ex.H = maxB - minY;
                        ex.IsGoldHighlighted = (ex.GoldScore >= 28.0);
                        joinedSameLine = true;
                        break;
                    }
                }
                if (!joinedSameLine) lineMerged.Add(b);
            }
            lineMerged.Sort((a, b) => a.Y.CompareTo(b.Y));

            // Pass 2: Merge wrapped continuation lines belonging to the same option
            var grouped = new List<OcrLineBox>();
            foreach (var b in lineMerged) {
                if (grouped.Count > 0) {
                    var prev = grouped[grouped.Count - 1];
                    double gapY = b.Y - (prev.Y + prev.H);
                    double leftDiff = Math.Abs(b.X - prev.X);
                    double rightDiff = Math.Abs((b.X + b.W) - (prev.X + prev.W));
                    double alignTol = Math.Max(45.0, prev.H * 2.0);
                    bool bothGold = b.IsGoldHighlighted && prev.IsGoldHighlighted && gapY < Math.Max(22.0, prev.H * 1.10);
                    // At 1920x1080, distinct single-line rows sit ~16-24px apart while wrapped continuation lines sit ~2-8px apart!
                    bool sameAlignWrapped = (gapY < Math.Min(10.5, prev.H * 0.46)
                        && b.IsGoldHighlighted == prev.IsGoldHighlighted
                        && (leftDiff < alignTol || rightDiff < alignTol));
                    if (bothGold || sameAlignWrapped) {
                        prev.Text = prev.Text + " " + b.Text;
                        double newRight = Math.Max(prev.X + prev.W, b.X + b.W);
                        prev.X = Math.Min(prev.X, b.X);
                        prev.W = newRight - prev.X;
                        prev.H = (b.Y + b.H) - prev.Y;
                        prev.GoldScore = Math.Max(prev.GoldScore, b.GoldScore);
                        continue;
                    }
                }
                grouped.Add(b);
            }

            // Enforce KCD2 UI invariant: at most ONE option carries the active gold banner (highest GoldScore >= 28)
            int bestGoldIdx = -1;
            double bestGoldVal = 28.0;
            for (int i = 0; i < grouped.Count; i++) {
                if (grouped[i].GoldScore >= bestGoldVal) {
                    bestGoldVal = grouped[i].GoldScore;
                    bestGoldIdx = i;
                }
            }
            for (int i = 0; i < grouped.Count; i++) {
                grouped[i].IsGoldHighlighted = (i == bestGoldIdx);
            }
            return grouped;
        }

        public List<OcrLineBox> DetectMenuOnBitmap(Bitmap bmp) {
            // KCD2 dynamically places the Skald choice menu on EITHER the left half (when Henry is on the right)
            // OR the right half (when Henry is on the left)!
            int cropX0 = Math.Max(0, (int)Math.Round(bmp.Width * 0.01));
            int cropY0 = Math.Max(0, (int)Math.Round(bmp.Height * 0.20));
            var raw = RunOcrOnRegion(bmp, 0.01, 0.20, 0.98, 0.58, true);
            var grouped = GroupMenuOptions(raw, bmp.Width * 0.98);
            int bestGoldIdx = -1;
            double bestGoldVal = 28.0;
            for (int i = 0; i < grouped.Count; i++) {
                grouped[i].GoldScore = ComputeBoxGoldScore(bmp, cropX0, cropY0, grouped[i]);
                if (grouped[i].GoldScore >= bestGoldVal) {
                    bestGoldVal = grouped[i].GoldScore;
                    bestGoldIdx = i;
                }
            }

            // Polarity fallback: when a dark-charcoal-on-gold banner sits next to white-on-dark rows over bright sky,
            // full-screen WinRT OcrEngine can binarize for white-on-dark and miss the gold banner's dark text (`t0.png`).
            // If no gold box was found, scan for a >=160px gold parchment band and run single-polarity OCR on that strip!
            if (bestGoldIdx < 0) {
                int yMinScan = cropY0;
                int yMaxScan = Math.Min(bmp.Height - 1, cropY0 + (int)Math.Round(bmp.Height * 0.58));
                int gTop = int.MaxValue, gBot = -1, gLeft = int.MaxValue, gRight = -1;
                for (int py = yMinScan; py <= yMaxScan; py += 6) {
                    int rowHits = 0, rFirst = -1, rLast = -1;
                    for (int px = 8; px < bmp.Width - 8; px += 14) {
                        Color c = bmp.GetPixel(px, py);
                        if (c.R >= 180 && c.G >= 160 && c.B >= 65 && c.B <= 190 && (c.R - c.B) >= 38 && (c.G - c.B) >= 24) {
                            rowHits++;
                            if (rFirst < 0) rFirst = px;
                            rLast = px;
                        }
                    }
                    if (rowHits >= 12 && (rLast - rFirst) >= 160) {
                        if (gBot >= 0 && (py - gBot) > 18) break;
                        if (py < gTop) gTop = py;
                        if (py > gBot) gBot = py;
                        if (rFirst < gLeft) gLeft = rFirst;
                        if (rLast > gRight) gRight = rLast;
                    }
                }
                if (gBot > gTop && (gBot - gTop) <= (int)(bmp.Height * 0.14)) {
                    int bx0 = Math.Max(0, gLeft - 24);
                    int by0 = Math.Max(0, gTop - 10);
                    int bw = Math.Min(bmp.Width - bx0, (gRight - bx0) + 32);
                    int bh = Math.Min(bmp.Height - by0, (gBot - by0) + 20);
                    var stripBoxes = RunOcrOnRegion(bmp, (double)bx0 / bmp.Width, (double)by0 / bmp.Height, (double)bw / bmp.Width, (double)bh / bmp.Height, false);
                    if (stripBoxes.Count > 0) {
                        var sb = new StringBuilder();
                        foreach (var sbox in stripBoxes) {
                            string cl = Regex.Replace(sbox.Text, @"^[\+\*\•\-\✦\♦\·]+\s*|\s*[\+\*\•\-\✦\♦\·]+$", "").Trim();
                            if (cl.Length > 1) { if (sb.Length > 0) sb.Append(" "); sb.Append(cl); }
                        }
                        string goldText = sb.ToString().Trim();
                        if (goldText.Length >= 2) {
                            grouped.Add(new OcrLineBox {
                                X = Math.Max(0, bx0 - cropX0) + stripBoxes[0].X,
                                Y = Math.Max(0, by0 - cropY0) + stripBoxes[0].Y,
                                W = stripBoxes[0].W,
                                H = stripBoxes[0].H,
                                Text = goldText,
                                GoldScore = 85.0,
                                MeanR = 215, MeanG = 198, MeanB = 125,
                                IsGoldHighlighted = true
                            });
                            grouped.Sort((a, b) => a.Y.CompareTo(b.Y));
                            bestGoldVal = 85.0;
                            for (int i = 0; i < grouped.Count; i++) {
                                if (grouped[i].GoldScore >= 84.9) { bestGoldIdx = i; break; }
                            }
                        }
                    }
                }
            }

            for (int i = 0; i < grouped.Count; i++) {
                grouped[i].IsGoldHighlighted = (i == bestGoldIdx);
            }
            return grouped;
        }

        private static ImageCodecInfo GetJpegCodec() {
            foreach (var c in ImageCodecInfo.GetImageEncoders()) {
                if (c.FormatID == ImageFormat.Jpeg.Guid) return c;
            }
            return null;
        }

        private void StartVideoCapture() {
            _videoAudioStartSample = _audio.CurrentSampleIndex;
            _burstDir = Path.Combine(_outDir, "video_frames");
            Directory.CreateDirectory(_burstDir);
            string tsPath = Path.Combine(_burstDir, "timestamps.tsv");
            if (File.Exists(tsPath)) File.Delete(tsPath);
            _burstVideoActive = true;
            _burstThread = new Thread(() => {
                Rectangle b = SystemInformation.VirtualScreen;
                int tw = 1280;
                int th = Math.Max(360, ((int)Math.Round(1280.0 * b.Height / Math.Max(1, b.Width)) / 2) * 2);
                ImageCodecInfo jpgCodec = GetJpegCodec();
                var encParams = new EncoderParameters(1);
                encParams.Param[0] = new EncoderParameter(System.Drawing.Imaging.Encoder.Quality, 88L);

                using (var full = new Bitmap(b.Width, b.Height, PixelFormat.Format24bppRgb))
                using (var gFull = Graphics.FromImage(full))
                using (var half = new Bitmap(tw, th, PixelFormat.Format24bppRgb))
                using (var gHalf = Graphics.FromImage(half)) {
                    gHalf.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.Bilinear;
                    var sw = Stopwatch.StartNew();
                    int idx = 0;
                    while (_burstVideoActive) {
                        long due = idx * 100L; // 10 fps direct DWM tone-mapped SDR capture (zero HDR10 PQ wash-out!)
                        long nowMs = sw.ElapsedMilliseconds;
                        if (nowMs < due) {
                            Thread.Sleep((int)Math.Min(35, due - nowMs));
                            continue;
                        }
                        try {
                            long capMs = sw.ElapsedMilliseconds;
                            gFull.CopyFromScreen(b.Left, b.Top, 0, 0, b.Size);
                            gHalf.DrawImage(full, 0, 0, tw, th);
                            string jpg = Path.Combine(_burstDir, string.Format("f_{0:D5}.jpg", idx));
                            if (jpgCodec != null) half.Save(jpg, jpgCodec, encParams);
                            else half.Save(jpg, ImageFormat.Jpeg);
                            File.AppendAllText(tsPath, string.Format(CultureInfo.InvariantCulture, "{0}\t{1}\n", idx, capMs), Utf8NoBom);
                            idx++;
                        } catch { Thread.Sleep(100); }
                    }
                }
            }) { IsBackground = true };
            _burstThread.Start();
            Log("Video capture started (10fps 1280p DWM SDR frames + uninterrupted WASAPI audio)");
        }

        private void StopVideoCapture() {
            if (!_burstVideoActive) return;
            _burstVideoActive = false;
            if (_burstThread != null) { _burstThread.Join(2000); _burstThread = null; }
            string fullWav = Path.Combine(_outDir, "full_run_audio.wav");
            var meta = _audio.SaveSlice16k(_videoAudioStartSample, fullWav);
            Log("Video capture stopped; full audio saved (" + meta["duration_sec"] + "s)");
        }

        private void ExecuteDialogStep(int stepIdx, int attemptIdx, Action resetClosedFlag, Func<bool> pollInDialogClosed) {
            string ackKey = "qtest_ack_" + stepIdx + "_" + attemptIdx;
            var step = _steps.Get(stepIdx);
            if (step == null || !step.ContainsKey("dialog")) {
                WriteAck(ackKey, "err:no_dialog_step");
                return;
            }
            var dlg = step["dialog"] as Dictionary<string, object>;
            var turns = new ArrayListWrapper(dlg.ContainsKey("turns") ? dlg["turns"] : null);
            bool alreadyOpen = step.ContainsKey("already_open_forced") && Convert.ToBoolean(step["already_open_forced"]);

            Log(string.Format("Dialog step {0}: {1} ({2} choice turns, forced={3})",
                stepIdx, dlg["dialog_name"], turns.Count, alreadyOpen));

            int sliceStart = (_preTalkSampleStep == stepIdx && _preTalkSampleStart >= 0)
                ? _preTalkSampleStart
                : _audio.CurrentSampleIndex;
            _preTalkSampleStep = -1;
            _preTalkSampleStart = -1;

            var seenSubs = new List<string>();
            string lastSubNorm = "";
            DateTime speechActiveAt = DateTime.Now;
            bool abortedEarly = false;
            string abortReason = "";

            for (int tIdx = 0; tIdx < turns.Count; tIdx++) {
                var turn = turns.Get(tIdx);
                string wantPrompt = Convert.ToString(turn["prompt_text"]);
                string wantSeq = Convert.ToString(turn["sequence"]);
                double expectedRefSec = 0.0;
                object respListObj = (tIdx == 0)
                    ? (dlg.ContainsKey("opening_responses") ? dlg["opening_responses"] : null)
                    : (turns.Get(tIdx - 1).ContainsKey("responses") ? turns.Get(tIdx - 1)["responses"] : null);
                var respWrap = new ArrayListWrapper(respListObj);
                for (int ri = 0; ri < respWrap.Count; ri++) {
                    var rMap = respWrap.Get(ri);
                    if (rMap != null && rMap.ContainsKey("ref_len")) {
                        try { expectedRefSec += Convert.ToDouble(rMap["ref_len"], CultureInfo.InvariantCulture); } catch { }
                    }
                }
                double silentNoMenuLimitSec = Math.Max(13.5, Math.Min(38.0, expectedRefSec + 5.0));
                DateTime turnStartedAt = DateTime.Now;
                DateTime minDeadline = DateTime.Now.AddSeconds(Math.Max(24.0, expectedRefSec + 10.0));
                DateTime hardCeiling = DateTime.Now.AddSeconds(Math.Max(65.0, expectedRefSec + 25.0));
                speechActiveAt = DateTime.Now;
                DateTime lastSpeechOrSubAt = DateTime.Now;
                int stableMenuPolls = 0;
                int unmatchedMenuPolls = 0;
                string prevMenuSig = "";
                List<OcrLineBox> activeOptions = null;

                // Never time out while NPC/Henry speech audio (RMS > 0.040, above ambient music) or subtitle pages are actively playing,
                // BUT abort fast (~9s) if the dialog sits completely silent with no new subtitle AND no gold choice menu!
                while (DateTime.Now < hardCeiling && (DateTime.Now < minDeadline || (DateTime.Now - speechActiveAt).TotalSeconds < 18.0)) {
                    if (tIdx >= 1 && pollInDialogClosed()) {
                        Log(string.Format("  WARN: Dialog closed early before turn {0} ({1})", tIdx, wantSeq));
                        abortedEarly = true;
                        abortReason = "early_close_turn_" + tIdx;
                        break;
                    }
                    if (_audio.RecentRms(0.35) > 0.040) {
                        speechActiveAt = DateTime.Now;
                        lastSpeechOrSubAt = DateTime.Now;
                    }

                    using (var bmp = CaptureDesktop()) {
                        // 1. Check bottom subtitle band (y: 0.78..0.97, x: 0.08..0.92)
                        var subBoxes = RunOcrOnRegion(bmp, 0.08, 0.78, 0.84, 0.19, false);
                        if (subBoxes.Count > 0) {
                            var sb = new StringBuilder();
                            foreach (var b in subBoxes) {
                                if (sb.Length > 0) sb.Append(" ");
                                sb.Append(b.Text);
                            }
                            string curSub = sb.ToString().Trim();
                            string curNorm = NormWords(curSub);
                            if (curNorm.Length >= 3 && curNorm != lastSubNorm) {
                                // Only extend speechActiveAt when a genuinely NEW subtitle line appears (never on 1-char OCR jitter of a static subtitle!)
                                bool isNewLine = string.IsNullOrEmpty(lastSubNorm) || WordOverlapScore(lastSubNorm, curNorm) < 0.82;
                                lastSubNorm = curNorm;
                                if (isNewLine) {
                                    speechActiveAt = DateTime.Now;
                                    lastSpeechOrSubAt = DateTime.Now;
                                    if (!seenSubs.Contains(curSub)) {
                                        seenSubs.Add(curSub);
                                        Log(string.Format("  [Sub s{0}/t{1}] {2}", stepIdx, tIdx, curSub));
                                    }
                                }
                            }
                        }

                        // 2. Check Skald choice menu band
                        var opts = DetectMenuOnBitmap(bmp);
                        // Guard against accidental Pause Menu ('Resume' / 'Save Game' / 'Load Game')
                        bool isPauseMenu = false;
                        foreach (var o in opts) {
                            string nt = NormWords(o.Text);
                            if (nt == "save game" || nt == "load game" || nt == "save quit") { isPauseMenu = true; break; }
                        }
                        if (isPauseMenu) {
                            Log("  Detected accidental Pause Menu during dialogue; pressing Escape to dismiss.");
                            Tap("escape", 70);
                            stableMenuPolls = 0;
                            prevMenuSig = "";
                            lastSpeechOrSubAt = DateTime.Now;
                            Thread.Sleep(500);
                            continue;
                        }
                        bool hasGold = false;
                        foreach (var o in opts) if (o.IsGoldHighlighted) hasGold = true;

                        if (opts.Count > 0 && hasGold) {
                            lastSpeechOrSubAt = DateTime.Now;
                            double topMatch = 0.0;
                            int topIdx = 0;
                            int curGoldIdx = -1;
                            for (int oi = 0; oi < opts.Count; oi++) {
                                if (opts[oi].IsGoldHighlighted) curGoldIdx = oi;
                                double sc = WordOverlapScore(wantPrompt, opts[oi].Text);
                                if (sc > topMatch) { topMatch = sc; topIdx = oi; }
                            }
                            // Fast wrong-menu check: if an interactive gold menu has sat on screen for >=7 polls (~2s)
                            // without containing `wantPrompt` (e.g. generic QA menu 'Can I ask you something?' scoring ~0.36
                            // against 'I have what you asked for.'), exit in 2s so quest_agent.lua can re-aim and retry!
                            if (topMatch < 0.48) {
                                unmatchedMenuPolls++;
                                stableMenuPolls = 0;
                                prevMenuSig = "";
                                if (unmatchedMenuPolls >= 7) {
                                    Log(string.Format("  WARN: Wrong menu open at step {0} turn {1} (topMatch={2:F2} for '{3}'); exiting menu immediately.", stepIdx, tIdx, topMatch, wantPrompt));
                                    int leaveIdx = opts.Count - 1;
                                    for (int k = 0; k < opts.Count; k++) {
                                        string nw = NormWords(opts[k].Text);
                                        if (nw.Contains("on my way") || nw.Contains("leave") || nw.Contains("think about")) leaveIdx = k;
                                    }
                                    for (int nav = 0; nav < 8; nav++) {
                                        int gIdx = -1;
                                        for (int k = 0; k < opts.Count; k++) if (opts[k].IsGoldHighlighted) { gIdx = k; break; }
                                        if (gIdx == leaveIdx || gIdx < 0) break;
                                        Tap(gIdx < leaveIdx ? "down" : "up", 65);
                                        Thread.Sleep(240);
                                        using (var bmpW = CaptureDesktop()) {
                                            var wOpts = DetectMenuOnBitmap(bmpW);
                                            if (wOpts.Count == opts.Count) opts = wOpts;
                                        }
                                    }
                                    Tap("enter", 80);
                                    abortedEarly = true;
                                    abortReason = "wrong_menu_turn_" + tIdx;
                                    break;
                                }
                                Thread.Sleep(280);
                                continue;
                            }
                            unmatchedMenuPolls = 0;
                            // Key signature on option count + gold index + matched prompt text (immune to villagers walking behind unselected rows!)
                            string sig = string.Format("{0}:{1}:{2}:{3}", opts.Count, curGoldIdx, topIdx, NormWords(opts[topIdx].Text));
                            if (sig == prevMenuSig) stableMenuPolls++;
                            else { prevMenuSig = sig; stableMenuPolls = 1; }

                            if (stableMenuPolls >= 2) {
                                activeOptions = opts;
                                string menuPng = Path.Combine(_outDir, string.Format("step_{0:D2}_turn_{1:D2}_menu.png", stepIdx, tIdx));
                                bmp.Save(menuPng, ImageFormat.Png);
                                break;
                            }
                        } else {
                            stableMenuPolls = 0;
                            prevMenuSig = "";
                            // Fast silent/menu-less dialog hang detector: respects `expectedRefSec + 5.0s` (so single-page lines
                            // never abort mid-sentence!) while failing in ~13.5s on menu-less camera locks!
                            if ((DateTime.Now - turnStartedAt).TotalSeconds >= silentNoMenuLimitSec
                                && (DateTime.Now - lastSpeechOrSubAt).TotalSeconds >= 12.5) {
                                Log(string.Format("  WARN: Dialog silent with no menu for {0:F1}s at step {1} turn {2} ({3}); aborting fast.",
                                    (DateTime.Now - lastSpeechOrSubAt).TotalSeconds, stepIdx, tIdx, wantSeq));
                                abortedEarly = true;
                                abortReason = "dialog_frozen_no_menu_turn_" + tIdx;
                                break;
                            }
                        }
                    }
                    Thread.Sleep(280);
                }

                // Save pre-choice speech audio slice (opening greeting for tIdx==0, or previous turn's response for tIdx>0)
                string preWavName = string.Format("step_{0:D2}_pre_turn_{1:D2}.wav", stepIdx, tIdx);
                var wavMeta = _audio.SaveSlice16k(sliceStart, Path.Combine(_outDir, preWavName));

                if (activeOptions == null || activeOptions.Count == 0) {
                    Log(string.Format("  WARN: Menu did not appear within timeout at step {0} turn {1} ({2})", stepIdx, tIdx, wantSeq));
                    try {
                        using (var bmpTo = CaptureDesktop()) {
                            bmpTo.Save(Path.Combine(_outDir, string.Format("step_{0:D2}_turn_{1:D2}_timeout.png", stepIdx, tIdx)), ImageFormat.Png);
                        }
                    } catch { }
                    abortedEarly = true;
                    if (string.IsNullOrEmpty(abortReason)) abortReason = "menu_timeout_turn_" + tIdx;
                    EmitEvent("dialog_pre_turn", new Dictionary<string, object> {
                        { "step_index", stepIdx }, { "turn_index", tIdx }, { "status", "menu_timeout" },
                        { "observed_subtitles", new List<string>(seenSubs) }, { "wav_file", preWavName }, { "wav_meta", wavMeta }
                    });
                    break;
                }

                // Match target prompt against visible menu options
                int bestIdx = 0;
                double bestScore = -1.0;
                var menuTexts = new List<string>();
                for (int i = 0; i < activeOptions.Count; i++) {
                    menuTexts.Add(activeOptions[i].Text);
                    double sc = WordOverlapScore(wantPrompt, activeOptions[i].Text);
                    if (sc > bestScore) { bestScore = sc; bestIdx = i; }
                }

                Log(string.Format("  [Menu s{0}/t{1}] matched row {2}/{3} (score={4:F2}) '{5}' vs want '{6}'",
                    stepIdx, tIdx, bestIdx + 1, activeOptions.Count, bestScore, activeOptions[bestIdx].Text, wantPrompt));

                EmitEvent("dialog_pre_turn", new Dictionary<string, object> {
                    { "step_index", stepIdx }, { "turn_index", tIdx }, { "status", "ok" },
                    { "observed_subtitles", new List<string>(seenSubs) },
                    { "menu_options", menuTexts }, { "matched_index", bestIdx }, { "match_score", Math.Round(bestScore, 3) },
                    { "wanted_sequence", wantSeq }, { "wanted_prompt", wantPrompt },
                    { "wav_file", preWavName }, { "wav_meta", wavMeta }
                });
                seenSubs.Clear();
                lastSubNorm = "";

                // Closed-loop Up/Down navigation verified by Gold-Banner RGB!
                for (int navTry = 0; navTry < 10; navTry++) {
                    int goldIdx = -1;
                    for (int i = 0; i < activeOptions.Count; i++) {
                        if (activeOptions[i].IsGoldHighlighted) { goldIdx = i; break; }
                    }
                    if (goldIdx == bestIdx || goldIdx < 0) break;
                    Tap(goldIdx < bestIdx ? "down" : "up", 65);
                    Thread.Sleep(260);
                    using (var bmpNav = CaptureDesktop()) {
                        var navOpts = DetectMenuOnBitmap(bmpNav);
                        if (navOpts.Count > 0) {
                            activeOptions = navOpts;
                            double navBest = -1.0;
                            for (int i = 0; i < activeOptions.Count; i++) {
                                double sc = WordOverlapScore(wantPrompt, activeOptions[i].Text);
                                if (sc > navBest) { navBest = sc; bestIdx = i; }
                            }
                        }
                    }
                }

                // Reset audio slice start & closed flag right before pressing Enter so this turn's spoken responses are captured cleanly!
                resetClosedFlag();
                sliceStart = _audio.CurrentSampleIndex;
                Tap("enter", 80);
                Thread.Sleep(450);
            }

            // Capture subtitles & audio for the final closing sequence ONLY when not aborted early!
            if (!abortedEarly) {
                DateTime closeDeadline = DateTime.Now.AddSeconds(65);
                DateTime lastFinalActAt = DateTime.Now;
                while (DateTime.Now < closeDeadline && !pollInDialogClosed()) {
                    if (_audio.RecentRms(0.35) > 0.040) lastFinalActAt = DateTime.Now;
                    using (var bmp = CaptureDesktop()) {
                        var subBoxes = RunOcrOnRegion(bmp, 0.08, 0.78, 0.84, 0.19, false);
                        if (subBoxes.Count > 0) {
                            var sb = new StringBuilder();
                            foreach (var b in subBoxes) {
                                if (sb.Length > 0) sb.Append(" ");
                                sb.Append(b.Text);
                            }
                            string curSub = sb.ToString().Trim();
                            string curNorm = NormWords(curSub);
                            if (curNorm.Length >= 3 && curNorm != lastSubNorm) {
                                bool isNewFinal = string.IsNullOrEmpty(lastSubNorm) || WordOverlapScore(lastSubNorm, curNorm) < 0.82;
                                lastSubNorm = curNorm;
                                if (isNewFinal) {
                                    lastFinalActAt = DateTime.Now;
                                    if (!seenSubs.Contains(curSub)) {
                                        seenSubs.Add(curSub);
                                        Log(string.Format("  [Sub s{0}/final] {1}", stepIdx, curSub));
                                    }
                                }
                            }
                        }
                    }
                    if ((DateTime.Now - lastFinalActAt).TotalSeconds >= 10.0) {
                        Log(string.Format("  WARN: Final turn silent for 10.0s without dialog_closed at step {0}; ending wait.", stepIdx));
                        break;
                    }
                    Thread.Sleep(260);
                }
                // Extra 350ms tail so trailing consonants finish cleanly in WASAPI buffer
                Thread.Sleep(350);
            }
            string finalWav = string.Format("step_{0:D2}_final_turn.wav", stepIdx);
            var finalMeta = _audio.SaveSlice16k(sliceStart, Path.Combine(_outDir, finalWav));
            EmitEvent("dialog_final_turn", new Dictionary<string, object> {
                { "step_index", stepIdx }, { "observed_subtitles", new List<string>(seenSubs) },
                { "wav_file", finalWav }, { "wav_meta", finalMeta }
            });
            string ackVal = abortedEarly ? ("err:" + abortReason) : "ok";
            WriteAck(ackKey, ackVal);
            Log("Dialog step " + stepIdx + " attempt " + attemptIdx + " completed (" + ackVal + ").");
        }

        private static double SampleScreenMeanLuma(Bitmap full) {
            int x0 = (int)(full.Width * 0.15), x1 = (int)(full.Width * 0.85);
            int y0 = (int)(full.Height * 0.15), y1 = (int)(full.Height * 0.78);
            int stepX = Math.Max(16, (x1 - x0) / 24);
            int stepY = Math.Max(16, (y1 - y0) / 16);
            double sum = 0, cnt = 0;
            for (int y = y0; y <= y1; y += stepY) {
                for (int x = x0; x <= x1; x += stepX) {
                    Color c = full.GetPixel(x, y);
                    sum += 0.299 * c.R + 0.587 * c.G + 0.114 * c.B;
                    cnt += 1;
                }
            }
            return cnt > 0 ? (sum / cnt) : 128.0;
        }

        public void RunLoop() {
            Native.ShowWindow(Native.GetConsoleWindow(), 0);
            Native.SetProcessDPIAware();
            Native.SetThreadExecutionState(0x80000003u);
            _audio.Start();

            Log("MoonshineQuestTest Driver active; watching " + _logPath);
            long logPos = 0;
            var closedDialogSteps = new HashSet<int>();
            DateTime gameGoneSince = DateTime.MinValue;
            DateTime lastHousekeep = DateTime.Now;
            DateTime lastGameHangCheck = DateTime.Now;
            DateTime lastLogGrowthAt = DateTime.Now;
            DateTime lastUnpauseEscapeAt = DateTime.MinValue;
            bool sawFirstQtestCmd = false;
            int notRespondingPolls = 0;
            DateTime hangWindowStart = DateTime.MinValue;
            DateTime lastLumaPoll = DateTime.MinValue;
            int hangAckSeq = 0;
            double hangAnchorX = 0, hangAnchorY = 0, hangAnchorZ = 0;
            double latestSteerX = 0, latestSteerY = 0, latestSteerZ = 0;
            int activeAsideStep = -1;
            int asideSampleStart = 0;
            var asideSubs = new List<string>();

            while (true) {
                if (File.Exists(Path.Combine(_outDir, "stop"))) {
                    Log("Stop marker found; shutting down.");
                    break;
                }
                if ((DateTime.Now - lastHousekeep).TotalSeconds >= 15.0) {
                    lastHousekeep = DateTime.Now;
                    foreach (Process lc in Process.GetProcessesByName("LiveCaptions")) {
                        try { lc.Kill(); } catch { }
                    }
                }
                Process[] kcProcs = Process.GetProcessesByName("KingdomCome");
                if (kcProcs.Length > 0) {
                    gameGoneSince = DateTime.MinValue;
                } else {
                    if (gameGoneSince == DateTime.MinValue) gameGoneSince = DateTime.Now;
                    else if ((DateTime.Now - gameGoneSince).TotalSeconds > (sawFirstQtestCmd ? 12.0 : 150.0)) {
                        Log("Game absent; exiting driver.");
                        break;
                    }
                }

                // Fast OS + Main-Thread Game-Hang Watchdog (every 3.0s): catches Not-Responding windows in 9s,
                // BugSplat crashes in 3s, modal pause screens in 14s, and frozen CryEngine main-loop hangs in 28s!
                if ((DateTime.Now - lastGameHangCheck).TotalSeconds >= 3.0) {
                    lastGameHangCheck = DateTime.Now;
                    Process[] bsProcs = Process.GetProcessesByName("BsSndRpt64");
                    if (bsProcs.Length > 0) {
                        Log("FATAL: BugSplat crash reporter detected; terminating immediately.");
                        EmitEvent("game_hang", new Dictionary<string, object> { { "reason", "bugsplat_crash" } });
                        foreach (var bp in bsProcs) { try { bp.Kill(); } catch { } }
                        foreach (var kp in kcProcs) { try { kp.Kill(); } catch { } }
                        break;
                    }
                    if (sawFirstQtestCmd && kcProcs.Length > 0) {
                        bool resp = true;
                        try { resp = kcProcs[0].Responding; } catch { }
                        if (!resp) notRespondingPolls++;
                        else notRespondingPolls = 0;

                        if (notRespondingPolls >= 3) {
                            string hangPng = "game_hung_not_responding.png";
                            try { using (var bh = CaptureDesktop()) bh.Save(Path.Combine(_outDir, hangPng), ImageFormat.Png); } catch { }
                            Log("FATAL: KingdomCome.exe window Not Responding for 9s; killing hung process.");
                            EmitEvent("game_hang", new Dictionary<string, object> { { "reason", "window_not_responding_9s" }, { "screenshot", hangPng } });
                            ReleaseMoveKeys();
                            foreach (var kp in kcProcs) { try { kp.Kill(); } catch { } }
                            break;
                        }

                        double logQuietSec = (DateTime.Now - lastLogGrowthAt).TotalSeconds;
                        if (logQuietSec >= 14.0 && (DateTime.Now - lastUnpauseEscapeAt).TotalSeconds >= 16.0) {
                            lastUnpauseEscapeAt = DateTime.Now;
                            Log(string.Format(CultureInfo.InvariantCulture, "WARN: kcd.log / Lua 8s heartbeat silent for {0:F1}s; pressing Escape once in case a pause/modal screen froze timers.", logQuietSec));
                            Tap("escape", 70);
                        }
                        if (logQuietSec >= 28.0) {
                            string hangPng = "game_hung_log_frozen.png";
                            try { using (var bh = CaptureDesktop()) bh.Save(Path.Combine(_outDir, hangPng), ImageFormat.Png); } catch { }
                            Log(string.Format(CultureInfo.InvariantCulture, "FATAL: KingdomCome main thread / Lua 8s heartbeat frozen for {0:F1}s; killing hung process.", logQuietSec));
                            EmitEvent("game_hang", new Dictionary<string, object> { { "reason", "main_thread_frozen_28s" }, { "screenshot", hangPng } });
                            ReleaseMoveKeys();
                            foreach (var kp in kcProcs) { try { kp.Kill(); } catch { } }
                            break;
                        }
                    }
                }

                if (_steering && DateTime.Now > _steerDeadline) {
                    ReleaseMoveKeys();
                    _steering = false;
                    Log("Steer timeout; released keys.");
                }
                if (_mapFtActive && DateTime.Now > _mapDeadline) {
                    _mapFtActive = false;
                    Tap("escape", 70);
                    WriteAck("qtest_map_" + _mapStepIdx, "timeout");
                }

                // Poll active SayAside self-talk subtitles while Lua collects aside
                if (activeAsideStep >= 0) {
                    using (var bmp = CaptureDesktop()) {
                        var subBoxes = RunOcrOnRegion(bmp, 0.08, 0.78, 0.84, 0.19, false);
                        if (subBoxes.Count > 0) {
                            var sb = new StringBuilder();
                            foreach (var b in subBoxes) { if (sb.Length > 0) sb.Append(" "); sb.Append(b.Text); }
                            string s = sb.ToString().Trim();
                            if (s.Length >= 3 && !asideSubs.Contains(s)) {
                                asideSubs.Add(s);
                                Log(string.Format("  [Aside s{0}] {1}", activeAsideStep, s));
                            }
                        }
                    }
                }

                List<string> newLines = ReadNewLogLines(ref logPos);
                if (newLines.Count > 0) lastLogGrowthAt = DateTime.Now;
                string[] latestPose = null;
                var icLoop = CultureInfo.InvariantCulture;
                for (int li = 0; li < newLines.Count; li++) {
                    string line = newLines[li];
                    int idx = line.IndexOf(_cmdPrefix);
                    if (idx < 0) continue;
                    sawFirstQtestCmd = true;
                    string rest = line.Substring(idx + _cmdPrefix.Length).Trim();
                    string[] p = rest.Split(new char[] { ' ' }, StringSplitOptions.RemoveEmptyEntries);
                    if (p.Length == 0) continue;
                    var ic = icLoop;

                    if (p[0] == "heartbeat") {
                        // 8s Lua main-thread heartbeat received; lastLogGrowthAt updated above.
                    } else if (p[0] == "cal_yaw") {
                        SmoothMouse(int.Parse(p[1], ic), 0, 10, 14);
                    } else if (p[0] == "cal_pitch") {
                        SmoothMouse(0, int.Parse(p[1], ic), 10, 14);
                    } else if (p[0] == "set_sens" && p.Length >= 3) {
                        _countsPerRadYaw = Math.Max(80.0, double.Parse(p[1], ic));
                        _countsPerRadPitch = Math.Max(80.0, double.Parse(p[2], ic));
                        Log(string.Format(ic, "Calibrated sensitivity yaw={0:F1} pitch={1:F1} counts/rad", _countsPerRadYaw, _countsPerRadPitch));
                    } else if (p[0] == "video_start") {
                        StartVideoCapture();
                    } else if (p[0] == "video_stop") {
                        StopVideoCapture();
                    } else if (p[0] == "steer_start" && p.Length >= 3) {
                        _stopDist = double.Parse(p[1], ic);
                        _steerDeadline = DateTime.Now.AddSeconds(double.Parse(p[2], ic));
                        _lastProgressTime = DateTime.Now;
                        _lastCheckX = 0; _lastCheckY = 0; _lastCheckZ = 0;
                        hangWindowStart = DateTime.MinValue;
                        string oldHangAck = Path.Combine(_ackDir, "qtest_softhang.txt");
                        if (File.Exists(oldHangAck)) { try { File.Delete(oldHangAck); } catch { } }
                        _prevYawErr = 0.0; _prevPitchErr = 0.0;
                        latestPose = null;
                        _steering = true;
                        Native.EnsureGameForeground();
                    } else if (p[0] == "steer_stop") {
                        ReleaseMoveKeys();
                        _steering = false;
                        hangWindowStart = DateTime.MinValue;
                        latestPose = null;
                    } else if (p[0] == "clear_softhang") {
                        hangWindowStart = DateTime.Now;
                        string shPath = Path.Combine(_ackDir, "qtest_softhang.txt");
                        if (File.Exists(shPath)) { try { File.Delete(shPath); } catch { } }
                    } else if (p[0] == "pose" && p.Length >= 14) {
                        // Collapse queued poses so only the freshest camera telemetry drives PD steering (zero batch overshoot!)
                        if (_steering) {
                            latestPose = p;
                            latestSteerX = double.Parse(p[1], ic);
                            latestSteerY = double.Parse(p[2], ic);
                            latestSteerZ = double.Parse(p[3], ic);
                            if (hangWindowStart == DateTime.MinValue) {
                                hangWindowStart = DateTime.Now;
                                hangAnchorX = latestSteerX; hangAnchorY = latestSteerY; hangAnchorZ = latestSteerZ;
                            } else {
                                double hdx = latestSteerX - hangAnchorX, hdy = latestSteerY - hangAnchorY, hdz = latestSteerZ - hangAnchorZ;
                                double hdist = Math.Sqrt(hdx * hdx + hdy * hdy + hdz * hdz);
                                if (hdist >= 3.2) {
                                    hangWindowStart = DateTime.Now;
                                    hangAnchorX = latestSteerX; hangAnchorY = latestSteerY; hangAnchorZ = latestSteerZ;
                                } else {
                                    double stalledSec = (DateTime.Now - hangWindowStart).TotalSeconds;
                                    if (stalledSec >= 10.0 && (DateTime.Now - lastLumaPoll).TotalSeconds >= 2.5) {
                                        lastLumaPoll = DateTime.Now;
                                        using (var bmpChk = CaptureDesktop()) {
                                            double luma = SampleScreenMeanLuma(bmpChk);
                                            if (luma < 24.0 || stalledSec >= 18.0) {
                                                string kind = (luma < 24.0) ? "dark_stall" : "spatial_stall";
                                                hangAckSeq++;
                                                Log(string.Format(ic, "WARN: Soft-hang #{0} detected ({1}, luma={2:F1}, moved={3:F2}m in {4:F1}s)", hangAckSeq, kind, luma, hdist, stalledSec));
                                                try { bmpChk.Save(Path.Combine(_outDir, string.Format("softhang_{0:D2}_{1}.png", hangAckSeq, kind)), ImageFormat.Png); } catch { }
                                                WriteAck("qtest_softhang_" + hangAckSeq, string.Format(ic, "{0}:{1:F1}:{2:F2}", kind, luma, hdist));
                                                hangWindowStart = DateTime.Now;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    } else if (p[0] == "aim_delta" && p.Length >= 3) {
                        SmoothMouse(int.Parse(p[1], ic), int.Parse(p[2], ic), 6, 14);
                    } else if (p[0] == "tap" && p.Length >= 2) {
                        int hold = p.Length >= 3 ? int.Parse(p[2], ic) : 70;
                        Tap(p[1], hold);
                    } else if (p[0] == "ocr_hud" && p.Length >= 3) {
                        int sIdx = int.Parse(p[1], ic);
                        string tag = p[2];
                        using (var bmp = CaptureDesktop()) {
                            string png = Path.Combine(_outDir, string.Format("step_{0:D2}_{1}.png", sIdx, tag));
                            bmp.Save(png, ImageFormat.Png);
                            var boxes = RunOcrOnRegion(bmp, 0.55, 0.55, 0.44, 0.43, false);
                            var txts = new List<string>();
                            foreach (var b in boxes) txts.Add(b.Text);
                            EmitEvent("ocr_hud", new Dictionary<string, object> {
                                { "step_index", sIdx }, { "tag", tag }, { "screenshot", Path.GetFileName(png) }, { "ocr_lines", txts }
                            });
                            WriteAck("qtest_ocr_" + sIdx + "_" + tag, string.Join(" | ", txts.ToArray()));
                        }
                    } else if (p[0] == "aside_start" && p.Length >= 2) {
                        activeAsideStep = int.Parse(p[1], ic);
                        asideSampleStart = _audio.CurrentSampleIndex;
                        asideSubs.Clear();
                    } else if (p[0] == "aside_stop" && p.Length >= 2) {
                        int sIdx = int.Parse(p[1], ic);
                        string wavName = string.Format("step_{0:D2}_aside.wav", sIdx);
                        var meta = _audio.SaveSlice16k(asideSampleStart, Path.Combine(_outDir, wavName));
                        EmitEvent("aside_captured", new Dictionary<string, object> {
                            { "step_index", sIdx }, { "observed_subtitles", new List<string>(asideSubs) },
                            { "wav_file", wavName }, { "wav_meta", meta }
                        });
                        activeAsideStep = -1;
                    } else if (p[0] == "map_ft_start" && p.Length >= 4) {
                        _mapStepIdx = int.Parse(p[1], ic);
                        _mapDestX = double.Parse(p[2], ic);
                        _mapDestY = double.Parse(p[3], ic);
                        _mapDeadline = DateTime.Now.AddSeconds(28);
                        _mapSpiralIdx = 0;
                        _mapFtActive = true;
                        ReleaseMoveKeys();
                        Native.EnsureGameForeground();
                        Rectangle vs = SystemInformation.VirtualScreen;
                        Point mapCenter = new Point(vs.Left + (int)(vs.Width * 0.38), vs.Top + (int)(vs.Height * 0.50));
                        Cursor.Position = mapCenter;
                        Tap("m", 80);
                        // Wait 2.3s for ApseMap's initial zoom-in animation (`OnUpdatingChanged`) to settle,
                        // then zoom out 16 clicks so even Kuttenberg's city detail submap transitions out to the regional map!
                        Thread.Sleep(2300);
                        for (int zw = 0; zw < 16; zw++) {
                            Native.MouseWheel(-120);
                            Thread.Sleep(55);
                        }
                        Native.MouseMoveRel(8, -8);
                        _lastMapMove = DateTime.Now;
                        Log(string.Format(ic, "Map Fast Travel opened & zoomed out toward ({0:F1}, {1:F1})", _mapDestX, _mapDestY));
                    } else if (p[0] == "map_pose" && p.Length >= 4) {
                        if (!_mapFtActive) continue;
                        double cx = double.Parse(p[1], ic);
                        double cy = double.Parse(p[2], ic);
                        string ftName = p[3] == "NONE" ? "" : p[3];
                        bool onMapArea = p.Length < 5 || p[4] == "1";
                        double dxW = _mapDestX - cx;
                        double dyW = _mapDestY - cy;
                        double distW = Math.Sqrt(dxW * dxW + dyW * dyW);
                        if (!string.IsNullOrEmpty(ftName) && distW < 420.0) {
                            Log(string.Format(ic, "Fast Travel shield locked: '{0}' at dist={1:F1}m! Activating.", ftName, distW));
                            _mapFtActive = false;
                            using (var bmpMap = CaptureDesktop()) {
                                string mapPng = Path.Combine(_outDir, string.Format("step_{0:D2}_map_fast_travel.png", _mapStepIdx));
                                bmpMap.Save(mapPng, ImageFormat.Png);
                            }
                            // Trigger `start_fast_travel` ('e') -> wait for ApseModalDialog ('Do you want to travel to...?') -> confirm ('e' + 'x')!
                            Tap("e", 90);
                            Thread.Sleep(750);
                            Tap("e", 85);
                            Thread.Sleep(260);
                            Tap("x", 85);
                            WriteAck("qtest_map_" + _mapStepIdx, "ok:" + ftName);
                        } else if ((DateTime.Now - _lastMapMove).TotalMilliseconds >= 95) {
                            _lastMapMove = DateTime.Now;
                            Rectangle vs = SystemInformation.VirtualScreen;
                            Point mapCenter = new Point(vs.Left + (int)(vs.Width * 0.38), vs.Top + (int)(vs.Height * 0.50));
                            if (!onMapArea || cx < 80.0 || cx > 4050.0 || cy < 80.0 || cy > 4050.0) {
                                // Off active map canvas (`GetCurrentCursorPos` invalid): recenter cleanly without dragging!
                                Cursor.Position = mapCenter;
                                Native.MouseMoveRel(8, -8);
                                _lastMapMove = DateTime.Now.AddMilliseconds(120);
                                continue;
                            }
                            Point cp = Cursor.Position;
                            bool nearBorder = cp.X < vs.Left + 180 || cp.X > vs.Left + (int)(vs.Width * 0.68) || cp.Y < vs.Top + 160 || cp.Y > vs.Bottom - 160;
                            if (distW > 220.0 || nearBorder) {
                                // Pan ApseMap parchment via simulated Left-Mouse Click-and-Drag (drag left = view East +X; drag down = view North +Y)!
                                Cursor.Position = mapCenter;
                                Thread.Sleep(25);
                                int dragX = (int)Math.Round(Math.Max(-360.0, Math.Min(360.0, -dxW * 0.95)));
                                int dragY = (int)Math.Round(Math.Max(-260.0, Math.Min(260.0, dyW * 0.95)));
                                if (dragX == 0 && dragY == 0) dragX = -50;
                                Native.MouseLeftDrag(dragX, dragY);
                                Cursor.Position = mapCenter;
                                Native.MouseMoveRel(6, -6);
                                _lastMapMove = DateTime.Now.AddMilliseconds(180);
                            } else if (distW > 20.0) {
                                // Fine proportional mouse steering onto shield (+X East -> +dx, +Y North -> -dy!)
                                double gain = 0.55;
                                int mdx = (int)Math.Round(Math.Max(-60, Math.Min(60, dxW * gain)));
                                int mdy = (int)Math.Round(Math.Max(-60, Math.Min(60, -dyW * gain)));
                                if (mdx == 0 && mdy == 0) mdx = (dxW >= 0) ? 4 : -4;
                                Native.MouseMoveRel(mdx, mdy);
                            } else {
                                // Tight spiral search right over the exact Fast Travel shield coordinates
                                _mapSpiralIdx++;
                                double ang = _mapSpiralIdx * 0.80;
                                double rad = 5.0 + (_mapSpiralIdx % 8) * 3.5;
                                double tx = _mapDestX + Math.Cos(ang) * rad;
                                double ty = _mapDestY + Math.Sin(ang) * rad;
                                int mdx = (int)Math.Round(Math.Max(-32, Math.Min(32, (tx - cx) * 0.85)));
                                int mdy = (int)Math.Round(Math.Max(-32, Math.Min(32, -(ty - cy) * 0.85)));
                                if (mdx == 0 && mdy == 0) mdx = 5;
                                Native.MouseMoveRel(mdx, mdy);
                            }
                        }
                    } else if (p[0] == "pre_talk_engage" && p.Length >= 2) {
                        ReleaseMoveKeys();
                        _steering = false;
                        int sIdx = int.Parse(p[1], ic);
                        _preTalkSampleStart = _audio.CurrentSampleIndex;
                        _preTalkSampleStep = sIdx;
                        Bitmap preBmp = CaptureDesktop();
                        // Tap E immediately before PNG encoding/OCR so moving NPCs never walk out of crosshair!
                        Tap("e", 85);
                        using (preBmp) {
                            string prePng = Path.Combine(_outDir, string.Format("step_{0:D2}_hud_prompt.png", sIdx));
                            preBmp.Save(prePng, ImageFormat.Png);
                            var hudBoxes = RunOcrOnRegion(preBmp, 0.65, 0.65, 0.35, 0.33, false);
                            var hudTexts = new List<string>();
                            foreach (var b in hudBoxes) hudTexts.Add(b.Text);
                            EmitEvent("hud_prompt", new Dictionary<string, object> {
                                { "step_index", sIdx }, { "screenshot", Path.GetFileName(prePng) }, { "ocr_lines", hudTexts }
                            });
                        }
                    } else if (p[0] == "exit_wrong_dialog") {
                        Log("Backing out of accidental bystander dialogue...");
                        DateTime exDl = DateTime.Now.AddSeconds(26);
                        while (DateTime.Now < exDl) {
                            using (var bmpEx = CaptureDesktop()) {
                                var optsEx = DetectMenuOnBitmap(bmpEx);
                                bool hasG = false;
                                foreach (var o in optsEx) if (o.IsGoldHighlighted) hasG = true;
                                if (optsEx.Count > 0 && hasG) {
                                    // Navigate to bottom row ("I'll be on my way." / "Leave") and press Enter
                                    int targetLast = optsEx.Count - 1;
                                    for (int k = 0; k < optsEx.Count; k++) {
                                        string nw = NormWords(optsEx[k].Text);
                                        if (nw.Contains("on my way") || nw.Contains("leave") || nw.Contains("end dialog")) {
                                            targetLast = k;
                                        }
                                    }
                                    for (int nav = 0; nav < 8; nav++) {
                                        int gIdx = -1;
                                        for (int k = 0; k < optsEx.Count; k++) if (optsEx[k].IsGoldHighlighted) { gIdx = k; break; }
                                        if (gIdx == targetLast || gIdx < 0) break;
                                        Tap(gIdx < targetLast ? "down" : "up", 65);
                                        Thread.Sleep(240);
                                        using (var bmpN = CaptureDesktop()) {
                                            var nO = DetectMenuOnBitmap(bmpN);
                                            if (nO.Count == optsEx.Count) optsEx = nO;
                                        }
                                    }
                                    Tap("enter", 80);
                                    break;
                                }
                            }
                            Thread.Sleep(300);
                        }
                    } else if (p[0] == "dialog_closed" && p.Length >= 2) {
                        closedDialogSteps.Add(int.Parse(p[1], ic));
                    } else if (p[0] == "dialog_run" && p.Length >= 2) {
                        ReleaseMoveKeys();
                        _steering = false;
                        int sIdx = int.Parse(p[1], ic);
                        int attIdx = (p.Length >= 3) ? int.Parse(p[2], ic) : 1;
                        closedDialogSteps.Remove(sIdx);
                        ExecuteDialogStep(sIdx, attIdx, () => {
                            var stale = ReadNewLogLines(ref logPos);
                            if (stale.Count > 0) lastLogGrowthAt = DateTime.Now;
                            string dcTag = _cmdPrefix + "dialog_closed ";
                            foreach (string el in stale) {
                                int eIdx = el.IndexOf(dcTag);
                                if (eIdx >= 0) {
                                    string sub = el.Substring(eIdx + dcTag.Length).Trim();
                                    int cId;
                                    if (int.TryParse(sub.Split(' ')[0], out cId) && cId != sIdx) closedDialogSteps.Add(cId);
                                }
                            }
                            closedDialogSteps.Remove(sIdx);
                        }, () => {
                            var extra = ReadNewLogLines(ref logPos);
                            if (extra.Count > 0) lastLogGrowthAt = DateTime.Now;
                            string dcTag = _cmdPrefix + "dialog_closed ";
                            foreach (string el in extra) {
                                int eIdx = el.IndexOf(dcTag);
                                if (eIdx >= 0) {
                                    string sub = el.Substring(eIdx + dcTag.Length).Trim();
                                    int cId;
                                    if (int.TryParse(sub.Split(' ')[0], out cId)) closedDialogSteps.Add(cId);
                                }
                            }
                            return closedDialogSteps.Contains(sIdx);
                        });
                        lastLogGrowthAt = DateTime.Now;
                    } else if (p[0] == "quit_driver") {
                        ReleaseMoveKeys();
                        StopVideoCapture();
                        _audio.Stop();
                        Log("quit_driver received; exiting cleanly.");
                        return;
                    }
                }

                if (_steering && latestPose != null && (DateTime.Now - _lastSteerApply).TotalMilliseconds >= 52.0) {
                    _lastSteerApply = DateTime.Now;
                    HandleSteerPose(latestPose, icLoop);
                }

                // If Map Fast Travel is open and no cursor event came for 500ms, nudge mouse to wake ApseMap tooltip event
                if (_mapFtActive && (DateTime.Now - _lastMapMove).TotalMilliseconds > 550) {
                    _lastMapMove = DateTime.Now;
                    Native.MouseMoveRel(12, -12);
                }

                Thread.Sleep(15);
            }

            ReleaseMoveKeys();
            StopVideoCapture();
            _audio.Stop();
        }

        private List<string> ReadNewLogLines(ref long logPos) {
            var res = new List<string>();
            if (!File.Exists(_logPath)) return res;
            try {
                using (var fs = new FileStream(_logPath, FileMode.Open, FileAccess.Read, FileShare.ReadWrite | FileShare.Delete)) {
                    if (fs.Length < logPos) logPos = 0;
                    if (fs.Length > logPos) {
                        fs.Seek(logPos, SeekOrigin.Begin);
                        using (var sr = new StreamReader(fs, Encoding.UTF8, false, 8192, true)) {
                            string ln;
                            while ((ln = sr.ReadLine()) != null) res.Add(ln);
                            logPos = fs.Position;
                        }
                    }
                }
            } catch { }
            return res;
        }

        private void HandleSteerPose(string[] p, CultureInfo ic) {
            double x = double.Parse(p[1], ic), y = double.Parse(p[2], ic), z = double.Parse(p[3], ic);
            double camX = double.Parse(p[4], ic), camY = double.Parse(p[5], ic), camZ = double.Parse(p[6], ic);
            double wx = double.Parse(p[7], ic), wy = double.Parse(p[8], ic), wz = double.Parse(p[9], ic);
            double distGoal = double.Parse(p[10], ic);
            int doorFlags = int.Parse(p[11], ic);
            int doorHint = doorFlags & 1;
            bool onStairs = (doorFlags & 2) != 0;
            bool flatIndoors = (doorFlags & 4) != 0;
            double aimZ = double.Parse(p[12], ic);
            double stamina = double.Parse(p[13], ic);

            if (distGoal <= _stopDist) {
                ReleaseMoveKeys();
                _steering = false;
                return;
            }

            // 3D unstick check (includes Z so climbing steep cellar stairs NEVER falsely triggers unstick!)
            double dxM = x - _lastCheckX, dyM = y - _lastCheckY, dzM = z - _lastCheckZ;
            double moved3d = Math.Sqrt(dxM * dxM + dyM * dyM + dzM * dzM);
            bool inTightSpace = onStairs || flatIndoors;
            if (moved3d >= (inTightSpace ? 0.28 : 0.40) || !_wHeld || distGoal <= _stopDist + 1.15) {
                _lastCheckX = x; _lastCheckY = y; _lastCheckZ = z; _lastProgressTime = DateTime.Now;
            } else if ((DateTime.Now - _lastProgressTime).TotalSeconds >= (inTightSpace ? 3.5 : 2.8)) {
                _lastProgressTime = DateTime.Now;
                _unstickToggle++;
                if (onStairs) {
                    if (_unstickToggle % 2 == 1) {
                        // First stair snag: hop over stone step lip + 240ms center nudge without backing down.
                        if (!_wHeld) { Native.KeyScan(0x11, false, false); _wHeld = true; }
                        Native.KeyScan(0x39, false, false); // Space hop over stone step lip
                        Thread.Sleep(130);
                        Native.KeyScan(0x39, false, true);
                        ushort nudge = ((_unstickToggle / 2) % 2 == 0) ? (ushort)0x1E : (ushort)0x20;
                        Native.KeyScan(nudge, false, false);
                        Thread.Sleep(240);
                        Native.KeyScan(nudge, false, true);
                        Log("Stair step-hop triggered at (" + x.ToString("F1", ic) + "," + y.ToString("F1", ic) + "," + z.ToString("F1", ic) + ")");
                    } else {
                        // Switchback landing / newel-post corner snag: tiny 200ms step off post + 380ms lateral clear + W!
                        ReleaseMoveKeys();
                        Native.KeyScan(0x1F, false, false);
                        Thread.Sleep(200);
                        Native.KeyScan(0x1F, false, true);
                        ushort nudge = ((_unstickToggle / 2) % 2 == 0) ? (ushort)0x20 : (ushort)0x1E;
                        Native.KeyScan(nudge, false, false);
                        Native.KeyScan(0x11, false, false);
                        _wHeld = true;
                        Thread.Sleep(380);
                        Native.KeyScan(nudge, false, true);
                        Log("Stair switchback corner clear triggered at (" + x.ToString("F1", ic) + "," + y.ToString("F1", ic) + "," + z.ToString("F1", ic) + ")");
                    }
                } else if (flatIndoors) {
                    // Flat indoor room (snagged on table/chest/bedpost): short 280ms step back + 360ms diagonal sidestep
                    ReleaseMoveKeys();
                    Native.KeyScan(0x1F, false, false);
                    Thread.Sleep(280);
                    Native.KeyScan(0x1F, false, true);
                    ushort strafe = (_unstickToggle % 2 == 0) ? (ushort)0x1E : (ushort)0x20;
                    Native.KeyScan(strafe, false, false);
                    Native.KeyScan(0x11, false, false);
                    _wHeld = true;
                    Thread.Sleep(360);
                    Native.KeyScan(strafe, false, true);
                    Log("Indoor furniture sidestep triggered at (" + x.ToString("F1", ic) + "," + y.ToString("F1", ic) + ")");
                } else {
                    // Outdoor street obstacle (wagon/stall): back off (S) then wide diagonal strafe (A/D + W)
                    ReleaseMoveKeys();
                    Native.KeyScan(0x1F, false, false); // S down
                    Thread.Sleep(420);
                    Native.KeyScan(0x1F, false, true);  // S up
                    ushort strafe = (_unstickToggle % 2 == 0) ? (ushort)0x1E : (ushort)0x20; // A or D
                    Native.KeyScan(strafe, false, false);
                    Native.KeyScan(0x11, false, false); // W down
                    _wHeld = true;
                    if (_unstickToggle % 3 == 0) {
                        Native.KeyScan(0x39, false, false);
                        Thread.Sleep(140);
                        Native.KeyScan(0x39, false, true);
                    }
                    Thread.Sleep(520);
                    Native.KeyScan(strafe, false, true);
                    Log("Unstick backup+strafe triggered at (" + x.ToString("F1", ic) + "," + y.ToString("F1", ic) + ")");
                }
            }

            double tx = wx - x, ty = wy - y;
            double tLen = Math.Sqrt(tx * tx + ty * ty);
            double cLen = Math.Sqrt(camX * camX + camY * camY);
            double yawErr = 0.0;
            int mdx = 0, mdy = 0;
            if (tLen > 0.05 && cLen > 1e-4) {
                tx /= tLen; ty /= tLen;
                double cx = camX / cLen, cy = camY / cLen;
                yawErr = Math.Atan2(cx * ty - cy * tx, cx * tx + cy * ty);
                double dYaw = yawErr - _prevYawErr;
                _prevYawErr = yawErr;
                if (Math.Abs(yawErr) >= 0.026) {
                    // Damped PD controller with gentle proportional gain (0.27) + derivative damping (0.07) -> silky zero-overshoot turns!
                    double maxStep = Math.Abs(yawErr) > 0.95 ? 54.0 : 34.0;
                    double rawDx = -(yawErr * 0.27 + dYaw * 0.07) * _countsPerRadYaw;
                    mdx = (int)Math.Round(Math.Max(-maxStep, Math.Min(maxStep, rawDx)));
                }
            }

            double dzEye = aimZ - (z + 1.68);
            double hDist = Math.Max(1.4, distGoal);
            double wantSinP = Math.Max(-0.55, Math.Min(0.55, dzEye / Math.Sqrt(hDist * hDist + dzEye * dzEye)));
            double pitchErr = Math.Asin(wantSinP) - Math.Asin(Math.Max(-0.99, Math.Min(0.99, camZ)));
            double dPitch = pitchErr - _prevPitchErr;
            _prevPitchErr = pitchErr;
            if (Math.Abs(pitchErr) >= 0.035) {
                double rawDy = -(pitchErr * 0.22 + dPitch * 0.05) * _countsPerRadPitch;
                mdy = (int)Math.Round(Math.Max(-22.0, Math.Min(22.0, rawDy)));
            }

            // Deliver mouse rotation across 3 smooth 4ms sub-steps so camera glides smoothly without jerky snaps
            if (mdx != 0 || mdy != 0) {
                int sx = 0, sy = 0;
                for (int s = 1; s <= 3; s++) {
                    int nx = (int)Math.Round(mdx * (s / 3.0));
                    int ny = (int)Math.Round(mdy * (s / 3.0));
                    Native.MouseMoveRel(nx - sx, ny - sy);
                    sx = nx; sy = ny;
                    if (s < 3) Thread.Sleep(4);
                }
            }

            bool wantW = Math.Abs(yawErr) < 0.95;
            bool wantShift = _shiftHeld
                ? (wantW && distGoal > 5.5 && Math.Abs(yawErr) < 0.55 && stamina > 18.0)
                : (wantW && distGoal > 8.5 && Math.Abs(yawErr) < 0.40 && stamina > 50.0);

            if (wantW && !_wHeld) { Native.KeyScan(0x11, false, false); _wHeld = true; }
            else if (!wantW && _wHeld) { Native.KeyScan(0x11, false, true); _wHeld = false; }

            if (wantShift && !_shiftHeld) { Native.KeyScan(0x2A, false, false); _shiftHeld = true; }
            else if (!wantShift && _shiftHeld) { Native.KeyScan(0x2A, false, true); _shiftHeld = false; }

            if (doorHint == 1 && (DateTime.Now - _lastDoorTap).TotalMilliseconds > 1400) {
                _lastDoorTap = DateTime.Now;
                Native.KeyScan(0x12, false, false);
                Thread.Sleep(45);
                Native.KeyScan(0x12, false, true);
                Log("Tapped E to open closed door ahead");
            }
        }
    }
}
'@

Add-Type -TypeDefinition $cs -ReferencedAssemblies @('System.Drawing', 'System.Windows.Forms', 'System.Web.Extensions')
$OcrCropDelegate = [MoonshineQuestTest.OcrCropFn]$OcrCropScript
if ($CompileCheckOnly) {
    if (Test-Path "$OutDir\test_menu.jpg") {
        $drvTest = New-Object MoonshineQuestTest.Driver($LogPath, $PlanPath, $OutDir, $AckDir, $RunId, $OcrCropDelegate)
        $bmpM = [System.Drawing.Bitmap]::FromFile("$OutDir\test_menu.jpg")
        $opts = $drvTest.DetectMenuOnBitmap($bmpM)
        $bmpM.Dispose()
        Write-Output "DETECTED_MENU_COUNT=$($opts.Count)"
        for ($i = 0; $i -lt $opts.Count; $i++) {
            $o = $opts[$i]
            Write-Output ("  row[{0}] gold={1} rgb=({2:F0},{3:F0},{4:F0}) text='{5}'" -f $i, $o.IsGoldHighlighted, $o.MeanR, $o.MeanG, $o.MeanB, $o.Text)
        }
    }
    $testBmp = New-Object System.Drawing.Bitmap 320, 80
    $g = [System.Drawing.Graphics]::FromImage($testBmp)
    $g.Clear([System.Drawing.Color]::Black)
    $font = New-Object System.Drawing.Font("Arial", 20)
    $g.DrawString("Kunz Klein Talk", $font, [System.Drawing.Brushes]::White, 12, 20)
    $g.Dispose()
    $ms = New-Object System.IO.MemoryStream
    $testBmp.Save($ms, [System.Drawing.Imaging.ImageFormat]::Png)
    $ocrOut = $OcrCropDelegate.Invoke($ms.ToArray()).Trim()
    Write-Output "WIN_DRIVER_COMPILE_OK ocr='$ocrOut'"
    exit 0
}
$drv = New-Object MoonshineQuestTest.Driver($LogPath, $PlanPath, $OutDir, $AckDir, $RunId, $OcrCropDelegate)
$drv.RunLoop()
