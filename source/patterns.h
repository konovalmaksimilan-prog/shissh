#pragma once

namespace Patterns
{
    inline constexpr const char* NetworkGameClientPointer = "48 8B 05 ? ? ? ? 48 85 C0 74 15 80 B8 3F 14 2C 00 00 75 0C 83 B8 30 02 00 00 06 7C 03 B0 01 C3 32 C0 C3";
    inline constexpr const char* InputPointer = "48 8B 0D ? ? ? ? 8B D3 E8 ? ? ? ? ? ? ? ? F2 0F 11 45";
    inline constexpr const char* GetLocalPawn = "48 83 EC 28 83 F9 FF 75 ? 48 8B 0D ? ? ? ? 48 8D 54 24 30 48 8B 01 FF 90 10 03 00 00 8B 08 48 63 C1 4C 8D 05 ? ? ? ? 33 D2 4D 8B 04 C0 4D 85 C0 74 ? 45 8B 80 BC 06 00 00";
    inline constexpr const char* FrameStageNotify = "48 89 5C 24 ? 48 89 6C 24 ? 57 48 83 EC 40 48 8B F9 33 ED";
    inline constexpr const char* GetBaseEntity = "4C 8D 49 10 81 FA FE 7F 00 00 ? ? 8B CA C1 F9 09 83 F9 3F ? ? 48 63 C1 4D";

    inline constexpr const char* AgentSetModel = "40 53 48 83 EC ? 48 8B D9 4C 8B C2 48 8B 0D ? ? ? ? 48 8D 54 24";
    inline constexpr const char* AgentPrecache = "40 53 55 57 48 81 EC ? ? ? ? 48 8B 01 49 8B E8 48 8B FA";
    inline constexpr const char* AgentVoiceStart = "48 8B C4 55 53 56 57 41 54 48 8D A8 ? ? ? ? 48 81 EC ? ? ? ? 44 8B A5 ? ? ? ? 33 DB 4C 89 68";
    inline constexpr const char* AgentRulesDump = "48 83 EC 38 48 8B 0D ? ? ? ? 48 85 C9 74 ? 48 8B 01 FF 50 10 EB ? 33 C0 4C 8D 0D";
    inline constexpr const char* AgentRulesLevelInit = "48 89 5C 24 ? 48 89 6C 24 ? 56 41 54 41 55 41 56 41 57 48 81 EC 10 01 00 00";
    inline constexpr const char* AgentRulesLevelShutdown = "48 89 5C 24 ? 55 48 83 EC 20 8B 41 ? 48 8B D9 83 E8 01 48 89 7C 24 ? 48 63 F8 BD FF FF FF FF";
    inline constexpr const char* AgentWheelTable = "48 8D 3D ? ? ? ? 48 0F 45 F0 0F 1F 40 00 48 8B 17 48 8B CE FF 15 ? ? ? ? 85 C0 74 ? 48 83 C7 20 48 8D 05 ? ? ? ? 48 3B F8 75";
    inline constexpr const char* AgentWeaponRegistry = "48 8B C4 55 48 8D 68 E8 48 81 EC 10 01 00 00 48 8B 0D ? ? ? ? 4C 8D 44 24 30";
    inline constexpr const char* AgentRadioText = "48 89 5C 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 81 A5 ? ? ? ? FF FF 0F FF 33 F6 8B 5A 6C 48 8B FA 48 8B 52 60 4C 8B E9";
    inline constexpr const char* GloveSetBodyGroup = "E8 ? ? ? ? EB 0C 48 8B CF";
    inline constexpr const char* KnifeUpdateSubclass = "4C 8B DC 53 48 81 EC ? ? ? ? 48 8B 41";

    inline constexpr const char* KnifeInspect = "40 53 48 83 EC 40 48 8B 01 48 8B D9 FF 90 F0 0C 00 00 84 C0 75 ? 48 83 C4 40 5B C3";
    inline constexpr const char* KnifeReflect = "40 55 53 56 57 41 57 48 8D 6C 24 C9 48 81 EC A0 00 00 00 48 8D 05 ? ? ? ? 48 C7 45 CF B5 00 00 00 48 89 45 C7 4C 8D 45 E7 0F 10 45 C7 48 8D 05 ? ? ? ?";
    inline constexpr const char* AddKeyChainEntity = "44 88 44 24 ? 48 89 54 24 ? 48 89 4C 24 ? 55 53 56 57 41 54 41 55 41 56 41 57 48 8D AC 24";
    inline constexpr const char* EconItemViewSetOrAddAttributeValueByName = "40 53 48 83 EC ? 48 8B D9 48 81 C1 ? ? ? ? E8 ? ? ? ? 48 8B CB 48 83 C4";
    inline constexpr const char* EconItemViewRemoveAttribute = "40 53 48 83 EC 20 48 63 81 ? ? ? ? 44 0F B7 CA";
    inline constexpr const char* SetMeshGroupMask = "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8D 99 ? ? ? ? 48 8B 71";

    inline constexpr const char* RegenerateSkins = "48 83 EC ? E8 ? ? ? ? 48 85 C0 0F 84 ? ? ? ? 48 8B 10";
    inline constexpr const char* FindHudElement = "40 53 48 83 EC ? 48 8B 05 ? ? ? ? 48 8B D9 48 85 C0 74 ? 48 89 5C 24";
    inline constexpr const char* ClearHudWeapon = "E8 ? ? ? ? 8B F8 C6 84 24";
    inline constexpr const char* BuildModernSkin = "48 85 C9 0F 84 ? ? ? ? 48 8B C4 48 89 50 10";
    inline constexpr const char* FindHudKeychainAddon = "48 89 5C 24 18 57 41 56 41 57 48 83 EC 20 49 8B F9 45 8B F0 45 33 C9 4C 8B FA 48 8B D9 E8";
    inline constexpr const char* RemoveHudKeychainAddon = "48 83 EC 28 48 85 C9 0F 84 ? ? ? ? 48 8B 51 10 8B 42 30 0F BA E0 0B 73 07 C1 E8";

    inline constexpr const char* RasteriseSvg = "48 8B C4 48 89 58 ? 48 89 70 ? 48 89 78 ? 55 41 54 41 55 41 56 41 57 48 8D 68 ? 48 81 EC ? ? ? ? 4C 8B AD";

    inline constexpr const char* CreatePreviewItem = "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 48 B8 FF 7F FF 7F FF 7F FF 7F 48 8B FA 48 39 05 ? ? ? ? 48 8B F1 75 1A";
    // Function entry signatures for the native preview protobuf helpers.
    inline constexpr const char* PreviewBlockCtor = "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 48 8B C2 33 F6 48 83 C8 02 48 8B F9 45 84 C0 48 8B DA 48 0F 44 C2 48 89 41 08 48 8D 05 ? ? ? ? 48 89 01 33 C0 48 89 41 10 48 83 C1 18 E8 ? ? ? ? 48 89 5F 30";
    inline constexpr const char* PreviewParseFromArray = "48 89 5C 24 10 48 89 74 24 18 55 57 41 56 48 8D 6C 24 B9 48 81 EC B0 00 00 00 48 8B 05 ? ? ? ? 48 33 C4 48 89 45 37 48 8B 01 48 8B DA 48 8B F9 49 63 F0 FF 50 18";
    inline constexpr const char* PreviewBlockDtor = "48 89 5C 24 10 57 48 83 EC 20 48 8D 05 ? ? ? ? 48 8B D9 48 89 01 F6 41 08 01 74 ? 48 83 C1 08 E8 ? ? ? ? EB ? 48 8B 41 08 48 83 E0 FC 48 85 C0 75 ? 48 8D 4B 18 E8 ? ? ? ? 48 83 7B 40 00 48 8D 4B 30";

    inline constexpr const char* PreviewStickerInModelPanel = "48 85 D2 0F 84 ? ? ? ? 48 89 6C 24 18 57 48 83 EC 40 48 8B CA 48 89 5C 24 50 49 8B F9";
    inline constexpr const char* ReleaseCompositeMaterials = "48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 20 44 0F B6 F2 48 8B F9 E8 ? ? ? ? 45 33 FF 48 8B F0";

    inline constexpr const char* UiEnginePointer = "48 89 78 ? 48 89 0D ? ? ? ?";
    inline constexpr const char* RunPanoramaScript = "4C 89 4C 24 ? 4C 89 44 24 ? 48 89 54 24 ? 55 53 56 57 41 54 41 56";
    inline constexpr const char* MainMenuPanelPointer = "48 83 EC 28 48 8B 05 ? ? ? ? 48 8D 15 ? ? ? ? 48 8B 48 08 48 8B 01 FF 90 78 01 00 00 48 85 C0";
    inline constexpr const char* HudPanelPointer = "48 89 35 ? ? ? ? E8 ? ? ? ? 48 85";

    inline constexpr const char* PanoramaCreateRenderTargets = "4C 8B DC 55 57 41 55 49 8D AB 68 FD FF FF 48 81 EC 80 03 00 00 48 83 B9 98 00 00 00 00 48 8B F9 0F 85 ? ? ? ?";
    inline constexpr const char* PanoramaAcquireLayerRt = "40 53 56 48 83 EC 78 48 FF 81 A0 00 00 00 48 8D B1 D0 02 00 00 48 89 7C 24 68 48 8B F9";
    inline constexpr const char* PreviewPlayerConstructor = "48 89 5C 24 10 57 48 83 EC 20 48 8B F9 E8 ? ? ? ? C7 87 ? ? 00 00 00 00 80 3F 48 8D 05 ? ? ? ? 48 89 07";
    inline constexpr const char* ButtonRegistration = "45 33 C0 48 8D 15 ? ? ? ? 48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8B 05 ? ? ? ? 48 8D 0D ? ? ? ? 48 89 05 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 05";

    inline constexpr const char* GetLocalControllerByInternalId = "48 83 EC ? 83 F9 ? 75 ? 48 8B 0D ? ? ? ? 48 8D 54 24 ? 48 8B 01 FF 90 ? ? ? ? 8B 08 48 63 C1 48 8D 0D ? ? ? ? 48 8B 04 C1 48 83 C4 ? C3 CC CC CC CC CC CC CC CC CC CC CC CC CC 48 83 EC ? 83 F9";
    inline constexpr const char* FindMusicKitDefinitionCall = "E8 ? ? ? ? 48 85 C0 74 ? 48 8B 40 ? 4C 8B C7";
    inline constexpr const char* UpdateMusicBackground = "48 8B C4 55 57 48 8D 68 A8 48 81 EC 48 01 00 00 F3 0F 10 89 7C 01 00 00";
    inline constexpr const char* MusicEventHandler = "48 89 4C 24 08 55 53 57 41 54 41 55 41 56 48 8D AC 24 48 FB FF FF 48 81 EC B8 05 00 00";
    inline constexpr const char* PlayMusicCue = "40 55 53 57 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 48 63 DA 41 0F B7 F8 8D 43 F8 A9 FC FF FF FF";
}
