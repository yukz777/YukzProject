#pragma once // <--- ISSO É ESSENCIAL PARA CORRIGIR O ERRO C2011

// #define FFMax // Descomente se necessário

class Offsets {
public:
    // Base e Inicialização
    static inline uintptr_t Il2Cpp = 0x0;
    static inline uintptr_t InitBase = 0x983FF10;
    static inline uintptr_t StaticClass = 0x5C;

    // Match e LocalPlayer
    static inline uintptr_t CurrentMatch = 0x50;
    static inline uintptr_t MatchStatus = 0x3C;
    static inline uintptr_t LocalPlayer = 0x44;
    static inline uintptr_t DictionaryEntities = 0x68;

    // Dados do Jogador
    static inline uintptr_t Player_IsDead = 0x4C;
    static inline uintptr_t Player_Name = 0x24C;
    static inline uintptr_t Player_Data = 0x44;
    static inline uintptr_t Player_ShadowBase = 0x149C;
    static inline uintptr_t XPose = 0x78;

    // Avatar e Visibilidade
    static inline uintptr_t AvatarManager = 0x420;
    static inline uintptr_t Avatar = 0x94;
    static inline uintptr_t Avatar_IsVisible = 0x7C;
    static inline uintptr_t Avatar_Data = 0x10;
    static inline uintptr_t Avatar_Data_IsTeam = 0x51;

    // Câmera e Mira
    static inline uintptr_t FollowCamera = 0x3B0;
    static inline uintptr_t Camera = 0x14;
    static inline uintptr_t AimRotation = 0x368;
    static inline uintptr_t AuxAimRotation = 0x378;
    static inline uintptr_t MainCameraTransform = 0x1BC;
    static inline uintptr_t ViewMatrix = 0xBC;

    // Armas e Combate
    static inline uintptr_t Weapon = 0x35C;
    static inline uintptr_t WeaponData = 0x44;
    static inline uintptr_t WeaponRecoil = 0xC;
    static inline uintptr_t WeaponOnHand = 0x4C;
    static inline uintptr_t IsClientBot = 0x1E8;

    // Variáveis Diversas
    static inline uintptr_t ColliderHECFNHJKOMN = 0x404;
    static inline uintptr_t ColliderINICDNFOFJB = 0x50;
    static inline uintptr_t Vida = 0x10;
    static inline uintptr_t pomba = 0x488;
    static inline uintptr_t bisteca = 0x854;
    static inline uintptr_t arma = 0x38;
    static inline uintptr_t tiro = 0x2C;
    static inline uintptr_t telepneu = 0x0;
    static inline uintptr_t GhostMode = 0x38;
    static inline uintptr_t LPEIEILIKGC = 0x478;

    // Atributos e Timer
    static inline uintptr_t PlayerAttributes = 0x404;
    static inline uintptr_t NoReload2 = 0x89;
    static inline uintptr_t GameTimer = 0x24;
    static inline uintptr_t GameVariables = 0xB0;

    // Observador
    static inline uintptr_t CurrentObserver = 0x64;
    static inline uintptr_t ObserverPlayer = 0x28;

    // Ajustes de Câmera
    static inline uintptr_t RightcameraOffset = 0x38;
    static inline uintptr_t FOVcameraoffset = 0x44;
    static inline uintptr_t Backcameraoffset = 0x40;
    static inline uintptr_t Upcameraoffset = 0x3C;
    static inline uintptr_t Phase1CameraEulerAnglesY = 0x48;

    class Bones {
    public:
        static inline uintptr_t Head = 0x3B8;
        static inline uintptr_t Neck = 0x3C0;
        static inline uintptr_t Hip = 0x3C8;
        static inline uintptr_t Pelvis = 0x3C4;
        static inline uintptr_t Root = 0x3CC;
        static inline uintptr_t LeftShoulder = 0x3F0;
        static inline uintptr_t RightShoulder = 0x3EC;
        static inline uintptr_t LeftElbow = 0x3FC;
        static inline uintptr_t RightElbow = 0x400;
        static inline uintptr_t LeftHand = 0x3F4;
        static inline uintptr_t RightHand = 0x3F8;
        static inline uintptr_t LeftWrist = 0x3F4;
        static inline uintptr_t RightWrist = 0x3E4;
        static inline uintptr_t LeftCalf = 0x3D8;
        static inline uintptr_t RightCalf = 0x3D4;
        static inline uintptr_t LeftFoot = 0x3E0;
        static inline uintptr_t RightFoot = 0x3DC;
        static inline uintptr_t LeftAnkle = 0x3D4;
        static inline uintptr_t RightAnkle = 0x3D8;
    };
};