<?xml version="1.0" encoding="us-ascii"?>
<AnimDB FragDef="Animations/Mannequin/ADB/kcd_male_fragmentids.xml" TagDef="Animations/Mannequin/ADB/kcd_male_tags.xml">
	<FragmentList>
		<Party_Barrel_Drinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="8d571a61-8560-41ed-b897-454b20a84506" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="ba2da527-d749-4824-882d-7fbb0d8a044a" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4523293" />
					<Animation name="quest_wedding_stand_drink_barrel" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="1" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.6" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Barrel_Drinking_HoldingCup>
		<Party_Barrel_Drunk_Drinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="00ee10dc-6c72-436f-8887-4f99bc581059" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="3ca83949-10ac-4175-9346-188887ce2afd" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4858838" />
					<Animation name="quest_wedding_stand_drink_barrel_var" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="1" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.6" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Barrel_Drunk_Drinking_HoldingCup>
		<Party_DancingPlayerWithFemale_Player>
			<Fragment BlendOutDuration="0.2" GUID="d15655f4-d3c3-440f-8fa6-95722345e3d7" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Animation name="quest_wedding_dance_couple_in_player_m" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_a_player_m" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_out_player_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="AnimateCamera">
						<ProceduralParams>
							<Offset value="0" />
							<BlendPos value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="f1d9a8c6-04ad-4874-a962-5a8f6e7cf628" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Animation name="quest_wedding_dance_couple_in_player_m" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_b_player_m" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_out_player_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="AnimateCamera">
						<ProceduralParams>
							<Offset value="0" />
							<BlendPos value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="4d1a9c01-7e2b-4f80-9a11-000000000001" Tags="" FragTags="variant_03">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Animation name="quest_wedding_dance_couple_in_player_s" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_a_player_s" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_out_player_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="4d1a9c01-7e2b-4f80-9a11-000000000002" Tags="" FragTags="variant_04">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Animation name="quest_wedding_dance_couple_in_player_s" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_b_player_s" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_out_player_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="4d1a9c01-7e2b-4f80-9a11-000000000005" Tags="" FragTags="variant_05">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Animation name="quest_wedding_dance_couple_in_player_m" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_a_player_m" />
					<Blend ExitTime="-1" StartTime="0" Duration="0.2" />
					<Animation name="quest_wedding_dance_couple_out_player_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_DancingPlayerWithFemale_Player>
		<Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Leader>
			<Fragment BlendOutDuration="0.2" GUID="50bde5bb-388c-4387-8f31-248c0b9113b7" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="5e53f896-ecfd-477d-9118-74d556d998a6" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_drunk_sit_on_table_drink02_cheers_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Leader>
		<Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Minion>
			<Fragment BlendOutDuration="0.2" GUID="676727c8-973e-4bc9-b62e-1ac1c5fb8785" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_drunk_sit_on_table_drink02_cheers_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8db7ed21-752a-4dee-b3b1-53b95719ca7a" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Minion>
		<Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_Leader>
			<Fragment BlendOutDuration="0.2" GUID="05ecae0d-da74-4053-904b-107180323fce" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5503082" />
					<Animation name="quest_wedding_drunk_sit_on_table_drink02_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="225e594d-5c62-401a-92b7-c2880b5f28d6" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_Leader>
		<Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_Minion>
			<Fragment BlendOutDuration="0.2" GUID="0da5218a-4a02-41bc-873f-7c2b7689c53e" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.351666" />
					<Animation name="quest_wedding_drunk_sit_on_table_drink02_s" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="abd9e7f0-e06e-4f8e-b6ad-a9b5665fa899" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_Drunk_TalkingAndDrinkingAndCheering_PickingCup_Minion>
		<Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Leader>
			<Fragment BlendOutDuration="0.2" GUID="852cff68-b6ad-49b8-8513-65aed1073f19" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="b11f82fe-bb38-4dc2-a6b3-255be77808e6" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_sitting_on_table_drink_cheers_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Leader>
		<Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Minion>
			<Fragment BlendOutDuration="0.2" GUID="5e61d1e8-c116-470d-ad60-26202e3e7789" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="db7cd541-9de6-4800-b7a7-c5828116f36c" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_sitting_on_table_drink_cheers_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_01_Gestures_Minion>
		<Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_Leader>
			<Fragment BlendOutDuration="0.2" GUID="2fd285b6-2ae5-46df-a82c-cd97e2c4170c" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5087007" />
					<Animation name="quest_wedding_sitting_on_table_drink_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="904431d4-bd96-4801-8c04-ad1e6e208e88" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_Leader>
		<Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_Minion>
			<Fragment BlendOutDuration="0.2" GUID="3583f6d9-58d0-4285-8cdd-3a8b3f24a4a1" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5650722" />
					<Animation name="quest_wedding_sitting_on_table_drink_s" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8a943912-9c38-46d4-9d2b-aefe4c8856ed" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Sitting_TalkingAndDrinkingAndCheering_PickingCup_Minion>
		<Party_Duo_Standing_Dancing_In>
			<Fragment BlendOutDuration="0.2" GUID="48a6eed7-a864-4b90-af80-0b6934ff9db1" Tags="Scope_Looking">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="9dff1051-2fbd-41ae-b12b-6cf0e3db0547" Tags="">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4187749" />
					<Animation name="quest_wedding_dance_couple_in_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="4" StartTime="0" Duration="2" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Dancing_In>
		<Party_Duo_Standing_Dancing_Loop>
			<Fragment BlendOutDuration="0.2" GUID="12191781-5a57-4c51-9e96-158a8e58ca97" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="22ea5169-1937-4386-baa9-b01e3ccbb390" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3973001" />
					<Animation name="quest_wedding_dance_couple_b_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="cc91e7d7-2321-4d11-a21d-79acb09a7a00" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="e89ac9f3-f9e5-4d08-9558-444ccf554135" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3731409" />
					<Animation name="quest_wedding_dance_couple_a_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Dancing_Loop>
		<Party_Duo_Standing_Dancing_Out>
			<Fragment BlendOutDuration="0.2" GUID="4ce838e8-9589-4d2d-8fee-34d4962f76ba" Tags="">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4134062" />
					<Animation name="quest_wedding_dance_couple_out_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="2" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="true" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
					<Blend ExitTime="0.7" StartTime="0" Duration="0.8" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="7fa7fd9c-15a6-409d-96ef-c5610a3ae307" Tags="Scope_Looking">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Dancing_Out>
		<Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Leader>
			<Fragment BlendOutDuration="0.2" GUID="790fcc4a-39f1-4af1-872b-5fc078412ffa" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="7effc385-e51a-4a68-9664-b7e263baaef2" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_drunk_var2_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8931f517-311c-425e-b71a-31ebc128161f" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_drunk_var1_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="a33201e9-ba0e-40e8-9add-ec03659a4af8" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Leader>
		<Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Minion>
			<Fragment BlendOutDuration="0.2" GUID="8912413d-0722-484c-af56-6ac71aa2f401" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="a50b1315-aa95-44c5-a74b-94fafc69acac" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="ad2f97af-94cc-471b-8c84-afa5b974fc60" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_drunk_var1_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="f5348c0c-a24e-426a-ab85-25550dd87da3" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_drunk_var2_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Minion>
		<Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_Leader>
			<Fragment BlendOutDuration="0.2" GUID="24ee77f0-d95a-464a-9045-19d95fd391ae" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer />
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="f68a313e-840e-490f-9328-0daf796f9a47" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.434881" />
					<Animation name="quest_wedding_stand_cheers_drunk_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_Leader>
		<Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_Minion>
			<Fragment BlendOutDuration="0.2" GUID="f4b0dac6-dbef-4b02-b26b-bd4380c4b99e" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.6107062" />
					<Animation name="quest_wedding_stand_cheers_drunk_s" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Drunk_TalkingAndDrinkingAndCheering_HoldingCup_Minion>
		<Party_Duo_Standing_Talking_Leader>
			<Fragment BlendOutDuration="0.2" GUID="6d019358-a84e-4d1b-9478-d3612633d973" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.472462" />
					<Animation name="quest_wedding_stand_talk_02_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="a507bbc2-7ee1-4689-805a-29937266f77a" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5113851" />
					<Animation name="quest_wedding_stand_talk_03_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Talking_Leader>
		<Party_Duo_Standing_Talking_Minion>
			<Fragment BlendOutDuration="0.2" GUID="81e4ea19-0427-440d-9aa4-a4dc9aec9881" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4966212" />
					<Animation name="quest_wedding_stand_talk_02_s" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="e4a3700f-2d97-486d-a886-0943be26c123" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4858838" />
					<Animation name="quest_wedding_stand_talk_03_s" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_Talking_Minion>
		<Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Leader>
			<Fragment BlendOutDuration="0.2" GUID="127f61eb-af40-4157-b80b-0f9d9fee5cd5" Tags="" FragTags="variant_03">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_var3_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="158100d7-c380-47ee-9b8f-fd50d2daf259" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_var1_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="1906f6fc-500f-4eeb-a806-dc14db8b9fd6" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_var2_m" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="34031d44-6fb8-4c78-9a41-6d2338f095fc" Tags="Scope_Looking" FragTags="variant_03">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8b787e86-88d4-4f0b-b05e-e2e666cff6d6" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Leader>
		<Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Minion>
			<Fragment BlendOutDuration="0.2" GUID="0f179d03-5fb3-4b34-9f03-ac4d6ea095cb" Tags="" FragTags="variant_03">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_var3_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="156d0fb0-84f6-4ed0-b53d-56939ad3eb75" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_var2_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="4efea4b5-6ecb-4b92-a99d-3e4115f7e5f2" Tags="Scope_Looking" FragTags="variant_03">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8d624d62-f799-4e5f-820a-12b49a757b9a" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_cheers_var1_s" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="ed9eab72-6236-4804-aa98-b9207fa1da76" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_01_Gestures_Minion>
		<Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_Leader>
			<Fragment BlendOutDuration="0.2" GUID="4fc63cfc-184b-43ec-8625-94bd32604620" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4536715" />
					<Animation name="quest_wedding_stand_cheers_m" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_Leader>
		<Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_Minion>
			<Fragment BlendOutDuration="0.2" GUID="24a2aec3-203b-4280-ba2c-f5fe8d57b28f" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3624035" />
					<Animation name="quest_wedding_stand_cheers_s" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Duo_Standing_TalkingAndDrinkingAndCheering_HoldingCup_Minion>
		<Party_Kneeling_Drunk_ThrowingUp>
			<Fragment BlendOutDuration="0.2" GUID="3212df98-40ac-490e-8b39-78585fa36a90" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5006477" />
					<Animation name="quest_wedding_kneel_throw_up" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="a687ed22-8be5-45e5-ad24-55a7c0672cea" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Kneeling_Drunk_ThrowingUp>
		<Party_Leaning_Drinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="0aa36a0e-12cb-4b32-8d75-0665a383bbdd" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="3cbe768e-6b0f-43a3-bfef-325682c3d5f3" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5087007" />
					<Animation name="quest_wedding_stand_lean_drink" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Leaning_Drinking_HoldingCup>
		<Party_Leaning_Drinking_HoldingCup_In>
			<Fragment BlendOutDuration="0.2" GUID="7684b510-0d02-4663-ada5-8701862d848d" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3865626" />
					<Animation name="quest_wedding_relax_idle_transition_to_lean_drink" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.99" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="StartFromIdle">
						<ProceduralParams />
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="b7c2f02f-5d81-4286-bbf9-222a311cd876" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Leaning_Drinking_HoldingCup_In>
		<Party_Leaning_Drinking_HoldingCup_Out>
			<Fragment BlendOutDuration="0.2" GUID="4d6a438d-14f5-478b-b30c-890041e18c23" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="5d383bb5-8b60-4a5e-b810-736ee7545999" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_lean_drink_transition_to_relax_idle" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Leaning_Drinking_HoldingCup_Out>
		<Party_Leaning_Drunk_ThrowingUp>
			<Fragment BlendOutDuration="0.2" GUID="235812d3-b9cc-4f4c-8a6d-9bb5edf953a1" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="88db7db8-7523-42df-9682-30a33aa07516" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5113851" />
					<Animation name="quest_wedding_stand_throw_up" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="PositionAdjustAlignBone">
						<ProceduralParams>
							<UseZAxis value="false" />
							<RotateInAll value="false" />
							<AlignWOBone value="false" />
							<ForceAfterBlendIn value="true" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Leaning_Drunk_ThrowingUp>
		<Party_Lying_Drunk_Resting>
			<Fragment BlendOutDuration="0.2" GUID="0f06aa46-c238-4f4b-b3d8-c21e919aeb3f" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="16ab9857-bbdd-4659-b1cc-7e7b25f7378a" Tags="" FragTags="variant_03">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5006477" />
					<Animation name="quest_wedding_lying_drunked_03" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="46eb95f1-0645-4aca-af42-fee8d345ea43" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="4f63a377-2cf5-4e86-a975-7933dbc39562" Tags="" FragTags="variant_04">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="1.005751" />
					<Animation name="quest_drunken_monk_01" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="7a56b51d-eb96-4274-b8ba-a2c855a0c065" Tags="Scope_Looking" FragTags="variant_03">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8124d711-3fb9-4d21-b3d0-88d2cde35551" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5060164" />
					<Animation name="quest_wedding_lying_drunked_02" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="ff7f1de7-2e40-423b-a21e-ba03b6761d49" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4657511" />
					<Animation name="quest_wedding_lying_drunked_01" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Lying_Drunk_Resting>
		<Party_Sitting_Drunk_Drinking_PickingCup>
			<Fragment BlendOutDuration="0.2" GUID="0bc49deb-e62e-4ce7-b200-3d93fad216d0" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="drunk_sitting_idle01" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="Variation">
						<ProceduralParams>
							<FragmentId value="Party_Sitting_Drunk_Drinking_PickingCup_VAR" />
							<From value="2" />
							<To value="6" />
							<VarPct value="0" />
							<VarNum value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="88f2bd27-73c7-437b-b687-c2d0089efad0" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Sitting_Drunk_Drinking_PickingCup>
		<Party_Sitting_Drunk_Drinking_PickingCup_VAR>
			<Fragment BlendOutDuration="0.2" GUID="33bd0e66-9437-46f8-a532-4c2637fe46a9" Tags="sitting+Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="e21809b8-a8e3-4931-8aab-b7cdf5678774" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_drunk_sit_on_table_drink" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Sitting_Drunk_Drinking_PickingCup_VAR>
		<Party_Sitting_Talking>
			<Fragment BlendOutDuration="0.2" GUID="4def138a-8ceb-4d8e-9856-81002f072363" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4778307" />
					<Animation name="quest_wedding_sit_on_table" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="Variation">
						<ProceduralParams>
							<FragmentId value="Party_Sitting_Talking_VAR" />
							<From value="3" />
							<To value="8" />
							<VarPct value="0" />
							<VarNum value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Sitting_Talking>
		<Party_Sitting_Talking_VAR>
			<Fragment BlendOutDuration="0.2" GUID="64345097-4d84-42d1-8e18-6c921cc667f6" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.6687499" />
					<Animation name="quest_wedding_sitting_on_table_talk_var02" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="8bfd5c5b-4005-4d37-98e6-9ab584d8214c" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.6531249" />
					<Animation name="quest_wedding_sitting_on_table_talk_var03" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="d84ffa43-8813-4a22-9828-34454a58c9d9" Tags="sitting" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4499999" />
					<Animation name="quest_wedding_sitting_on_table_talk_var01" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="PushesPlayersOnly" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="GroundAlignment">
						<ProceduralParams>
							<Enable value="0" />
							<KeepZeroRootOffset value="false" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Sitting_Talking_VAR>
		<Party_Standing_Dancing>
			<Fragment BlendOutDuration="0.2" GUID="a30dc340-4aaf-44e1-9a55-ddd8c21bdf34" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="1" />
					<Animation name="quest_wedding_dance_var01" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Dancing>
		<Party_Standing_Dancing_In>
			<Fragment BlendOutDuration="0.2" GUID="dd63e3ac-68d4-4d6d-9e64-176e5b88c92c" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4509872" />
					<Animation name="quest_wedding_relax_idle_transition_to_dance_var01" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="StartFromIdle">
						<ProceduralParams />
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Dancing_In>
		<Party_Standing_Dancing_Out>
			<Fragment BlendOutDuration="0.2" GUID="ee60fac0-aeef-4bbe-a2ef-4a6580222ff0" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_dance_var01_transition_to_relax_idle" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Dancing_Out>
		<Party_Standing_Drinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="a05338e6-767e-44ac-b31f-c928258c88d1" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3154272" />
					<Animation name="quest_wedding_stand_drink" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="d202eb71-37f8-4748-a53d-8b7c50d5377a" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Standing_Drinking_HoldingCup>
		<Party_Standing_Drinking_HoldingCup_In>
			<Fragment BlendOutDuration="0.2" GUID="0f5af371-91b7-4e1b-9d8f-b243fd040fd1" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4845416" />
					<Animation name="quest_wedding_relax_idle_transition_to_stand_drink" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="StartFromIdle">
						<ProceduralParams />
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="fac841d6-a0a5-4477-b449-aa27794bc1ae" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Standing_Drinking_HoldingCup_In>
		<Party_Standing_Drinking_HoldingCup_Out>
			<Fragment BlendOutDuration="0.2" GUID="512118bb-5e60-4e9a-8c18-e199510ca91c" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="a8efedda-f1e8-4835-a3d4-8a7a8cf6b6f7" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_stand_drink_transition_to_relax_idle" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Drinking_HoldingCup_Out>
		<Party_Standing_Drunk_Drinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="b35a2aa9-e0e4-40bd-bc8d-e40e5fdf38df" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="d3cf1272-f106-4d3e-bf05-196c9b09c9ed" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4523293" />
					<Animation name="quest_wedding_stand_drink_drunk" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Drunk_Drinking_HoldingCup>
		<Party_Standing_Drunk_Talking>
			<Fragment BlendOutDuration="0.2" GUID="b4bb3292-7bfb-4c5b-8f2c-cb104e21c7c6" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="f0bffd80-bc1f-4676-865e-b4b7c2d0a87e" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4899103" />
					<Animation name="quest_wedding_stand_talk_drunk" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Drunk_Talking>
		<Party_Standing_Drunk_TalkingAndDrinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="c1c42910-095b-4d98-9d24-116d9f009a37" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4979634" />
					<Animation name="quest_wedding_stand_talk_drink_drunk" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="efe76b59-5ac0-4570-8655-874ebcf57978" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Standing_Drunk_TalkingAndDrinking_HoldingCup>
		<Party_Standing_PlayingFlute_HoldingFlute>
			<Fragment BlendOutDuration="0.2" GUID="9492afee-f813-4549-be72-b22b222f7c11" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Animation name="stand_plaing_flute_loop_fast" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="cc010b89-aa59-4f82-a330-aea6675dc36c" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Standing_PlayingFlute_HoldingFlute>
		<Party_Standing_PlayingLute_HoldingLute>
			<Fragment BlendOutDuration="0.2" GUID="c182d364-197c-4a3f-9036-d49cbcc1dd49" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Animation name="quest_playing_lute" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_PlayingLute_HoldingLute>
		<Party_Standing_Talking>
			<Fragment BlendOutDuration="0.2" GUID="7b270465-cff2-40d4-b3bf-dbbaa9aeb268" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2885837" />
					<Animation name="quest_wedding_stand_talk" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_Talking>
		<Party_Standing_TalkingAndDrinking_HoldingCup>
			<Fragment BlendOutDuration="0.2" GUID="9f0165f4-882c-4d28-9a9c-4c585ee3c629" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.4375654" />
					<Animation name="quest_wedding_stand_talk_drink_var01" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="a303c067-50f6-4ec8-a29a-1f9123eb10a7" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="bba75da9-9267-44c6-a639-ad4447d8f1ad" Tags="" FragTags="variant_02">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3624035" />
					<Animation name="quest_wedding_stand_talk_drink_var02" flags="Loop" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="d853f6bf-29d5-4a0e-8473-9671a5997628" Tags="Scope_Looking" FragTags="variant_02">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Standing_TalkingAndDrinking_HoldingCup>
		<Party_Standing_TalkingAndDrinking_HoldingCup_In>
			<Fragment BlendOutDuration="0.2" GUID="31bc879d-c663-4d5f-8482-fedd65d38f1d" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="ffbfbfa4-5358-406c-a4df-6ea35e8327df" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5248069" />
					<Animation name="quest_wedding_relax_idle_transition_to_cheer" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="StartFromIdle">
						<ProceduralParams />
					</Procedural>
				</ProcLayer>
			</Fragment>
		</Party_Standing_TalkingAndDrinking_HoldingCup_In>
		<Party_Standing_TalkingAndDrinking_HoldingCup_Out>
			<Fragment BlendOutDuration="0.2" GUID="d70fa0ea-a76a-4e05-9886-8f8c3a33aa4f" Tags="" FragTags="variant_01">
				<AnimLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.5" />
					<Animation name="quest_wedding_cheer_transition_to_relax_idle" />
				</AnimLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="MovementControlMethod">
						<ProceduralParams>
							<Horizontal value="2" />
							<Vertical value="0" />
							<XyMove value="0" />
							<ZMove value="0" />
							<Rotate value="0" />
							<Velocity value="0" />
							<Inertia value="0" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.3" />
					<Procedural type="ColliderMode">
						<ProceduralParams>
							<ColliderMode value="Interactive" />
						</ProceduralParams>
					</Procedural>
				</ProcLayer>
			</Fragment>
			<Fragment BlendOutDuration="0.2" GUID="e4941b24-175c-41c8-98ab-513562564cfb" Tags="Scope_Looking" FragTags="variant_01">
				<ProcLayer>
					<Blend ExitTime="0" StartTime="0" Duration="0.2" />
					<Procedural type="" />
				</ProcLayer>
			</Fragment>
		</Party_Standing_TalkingAndDrinking_HoldingCup_Out>
	</FragmentList>
	<FragmentBlendList>
		<Blend from="MotionMovement" to="Party_Kneeling_Drunk_ThrowingUp">
			<Variant from="walk+l_noweapon" to="" toFrag="variant_01">
				<Fragment BlendOutDuration="0.2" GUID="25436f23-88f3-459a-870f-d21e2375b158" selectTime="0" enterTime="0">
					<AnimLayer>
						<Blend ExitTime="0" StartTime="0.5" Duration="0.3998847" />
						<Animation name="beggar_kneel_in" />
						<Blend ExitTime="2.2" StartTime="0" Duration="0.7038078" terminal="1" />
					</AnimLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.3" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.3" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.2" />
						<Procedural type="" />
						<Blend ExitTime="1.1" StartTime="0" Duration="0.2" terminal="1" />
					</ProcLayer>
				</Fragment>
			</Variant>
			<Variant from="walk" to="" toFrag="variant_01">
				<Fragment BlendOutDuration="0.2" GUID="377b4f72-0580-4ae1-b575-7c978a7958ad" selectTime="0" enterTime="0">
					<AnimLayer>
						<Blend ExitTime="0" StartTime="0.5" Duration="0.3998847" />
						<Animation name="beggar_kneel_in" />
						<Blend ExitTime="2.2" StartTime="0" Duration="0.7038078" terminal="1" />
					</AnimLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.3" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.3" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.2" />
						<Procedural type="" />
						<Blend ExitTime="1.1" StartTime="0" Duration="0.2" terminal="1" />
					</ProcLayer>
				</Fragment>
			</Variant>
		</Blend>
		<Blend from="Party_Kneeling_Drunk_ThrowingUp" to="MotionIdle">
			<Variant from="" to="" fromFrag="variant_01">
				<Fragment BlendOutDuration="0.2" GUID="59bef56d-a9a7-46a2-b4c8-8c2180ad9779" selectTime="0" enterTime="0">
					<AnimLayer>
						<Blend ExitTime="0" StartTime="1.15" Duration="0.80416" />
						<Animation name="beggar_kneel_out" />
						<Blend ExitTime="3.483333" StartTime="0" Duration="0.2" terminal="1" />
					</AnimLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.2" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.2" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0" terminal="1" />
					</ProcLayer>
					<ProcLayer>
						<Blend ExitTime="0" StartTime="0" Duration="0.3" terminal="1" />
					</ProcLayer>
				</Fragment>
			</Variant>
		</Blend>
	</FragmentBlendList>
</AnimDB>