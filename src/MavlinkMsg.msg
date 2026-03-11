// =============================================================================
// MavlinkMsg.msg — MAVLink v2 메시지 정의 (OMNeT++ 메시지 컴파일러용)
// =============================================================================
// 파일 위치: drone_mtd_sim/src/mavlink/MavlinkMsg.msg
//
// 논문 대응:
//   - Section III-B: "MAVLink protocol" 기반 공격 시나리오
//   - Table V: UDP 14550 (MAVLink), TCP 5760 (SITL)
//   - Appendix: WiFi Deauth, MAVLink Injection, GPS Spoofing, DoS
//   - Table XIV: Feature Extraction (45D) — MAVLink 관련 필드
//
// MAVLink v2 프레임 구조 (https://mavlink.io/en/guide/serialization.html):
//   [0xFD][LEN][INC_F][CMP_F][SEQ][SYS][COMP][MSGID×3][PAYLOAD][CRC][SIG]
//
// 주요 메시지 (논문에서 사용):
//   HEARTBEAT (0)        — 드론 존재 감지, HoneyDrone 기만 핵심
//   SYS_STATUS (1)       — 배터리, 센서 상태
//   GPS_RAW_INT (24)     — GPS Spoofing 대상
//   ATTITUDE (30)        — 자세 데이터
//   GLOBAL_POSITION_INT (33) — 전역 위치
//   COMMAND_LONG (76)    — 제어 명령 (SET_MODE, ARM 등) → Hijack 대상
//   PARAM_SET (23)       — 파라미터 변조
//   SET_MODE (11)        — 비행 모드 변경 → Breach 조건
//   STATUSTEXT (253)     — 상태 메시지
// =============================================================================

import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;



// ── MAVLink 메시지 타입 (논문 Appendix: Attack Indicators) ──
enum MavlinkMsgType
{
    MAVLINK_HEARTBEAT       = 0;    // 존재 감지 + HoneyDrone beacon
    MAVLINK_SYS_STATUS      = 1;    // 시스템 상태
    MAVLINK_SET_MODE        = 11;   // 모드 변경 → Breach condition
    MAVLINK_PARAM_VALUE     = 22;   // 파라미터 값 응답
    MAVLINK_PARAM_SET       = 23;   // 파라미터 변조 공격
    MAVLINK_GPS_RAW_INT     = 24;   // GPS → Spoofing 대상
    MAVLINK_ATTITUDE        = 30;   // 자세 데이터
    MAVLINK_GLOBAL_POS_INT  = 33;   // 전역 위치
    MAVLINK_MISSION_ITEM    = 39;   // 미션 아이템 주입
    MAVLINK_COMMAND_LONG    = 76;   // 제어 명령 → Hijack
    MAVLINK_COMMAND_ACK     = 77;   // 명령 응답
    MAVLINK_STATUSTEXT      = 253;  // 상태 메시지
};

// ── 드론 역할 (논문 Table V) ──
enum DroneRole
{
    ROLE_FC          = 0;   // Flight Controller (10.13.0.2)
    ROLE_CC          = 1;   // Companion Computer (10.13.0.3)
    ROLE_GCS         = 2;   // Ground Control Station (10.13.0.4)
    ROLE_SIM         = 3;   // Simulator (10.13.0.5)
    ROLE_DECOY_GW    = 4;   // Decoy Gateway (10.13.0.7)
    ROLE_HONEY_DRONE = 5;   // Honey Drone (10.13.0.100)
    ROLE_ATTACKER    = 6;   // Attacker (외부)
    ROLE_EDGE_GW     = 7;   // Edge Gateway
};

// ── 공격 상태 (논문 Fig.5: S0~S5) ──
enum AttackPhase
{
    PHASE_INITIAL    = 0;   // S0: 초기 상태
    PHASE_RECON      = 1;   // S1: 정찰 (Reconnaissance)
    PHASE_DISCOVERY  = 2;   // S2: 서비스 발견 (Discovery)
    PHASE_EXPLOIT    = 3;   // S3: 공격 시도 (Exploit)
    PHASE_BREACH     = 4;   // S4: 침투 성공 (Breach)
    PHASE_DEFENDED   = 5;   // S5: 방어 성공 (Defended)
};

// =============================================================================
// MAVLink v2 패킷 — OMNeT++ Chunk으로 정의
// =============================================================================
class MavlinkPacket extends inet::FieldsChunk
{
    // ── MAVLink v2 Header (10 bytes) ──
    uint8_t  magic = 0xFD;           // MAVLink v2 식별자
    uint8_t  payloadLength;          // 페이로드 길이
    uint8_t  incompatFlags = 0;
    uint8_t  compatFlags = 0;
    uint8_t  sequence;               // 시퀀스 번호 (0~255)
    uint8_t  systemId;               // 시스템 ID (논문: sysId)
    uint8_t  componentId = 1;        // 컴포넌트 ID
    int      messageId;              // 메시지 타입 (MavlinkMsgType)

    // ── 메타데이터 ──
    int      senderRole;             // DroneRole enum
    int      attackPhase = 0;        // AttackPhase enum (공격 패킷용)
    bool     isSpoofed = false;      // GPS Spoofing 여부
    bool     isInjected = false;     // MAVLink Injection 여부
    bool     isFromHoneyDrone = false; // HoneyDrone 기만 패킷 여부
    int      attackerLevel = -1;     // L0~L4 (-1: 비공격)

    // ── HEARTBEAT 필드 (msg_id=0) ──
    int      mavType = 2;            // MAV_TYPE_QUADROTOR
    int      autopilotType = 3;      // MAV_AUTOPILOT_ARDUPILOTMEGA
    int      baseMode = 0;
    int      systemStatus = 4;       // MAV_STATE_ACTIVE

    // ── GPS 필드 (msg_id=24, 33) — GPS Spoofing 핵심 ──
    int      fixType = 3;            // 3D Fix
    double   latitude;               // degE7
    double   longitude;              // degE7
    double   altitude;               // mm
    double   groundspeed;            // cm/s
    int      satellitesVisible = 12;

    // ── ATTITUDE 필드 (msg_id=30) ──
    double   roll;                   // rad
    double   pitch;                  // rad
    double   yaw;                    // rad

    // ── COMMAND_LONG 필드 (msg_id=76) — Hijack 핵심 ──
    int      targetSystem;
    int      targetComponent;
    int      command;                // MAV_CMD (176=SET_MODE, 400=ARM)
    double   param1;
    double   param2;

    // ── 배터리 (논문 Table XIV: bat_v, bat_pct) ──
    int      batteryVoltage;         // mV
    int      batteryRemaining;       // % (0~100)

    // ── 타임스탬프 ──
    simtime_t creationTime;
};

// =============================================================================
// CTI Alert 메시지 — CTI Agent가 분류한 결과 (논문 Phase 2)
// =============================================================================
class CtiAlert extends inet::FieldsChunk
{
    // 논문 Table II: CTI Classifier Performance
    // Binary: Normal(0.79 F1) vs Attack(0.79 F1)
    // 5-class: Normal, Brute-force, Battery-spoofing, Flight-termination, GPS-injection
    int      classification;         // 0=Normal, 1~5=Attack type
    double   confidence;             // 논문: F1-score ≥ 0.7 기준
    string   mitreTactic;            // MITRE ATT&CK tactic ID
    double   threatScore;            // 0.0 ~ 1.0

    // 논문 Appendix: Attack Indicators
    bool     isWifiDeauth = false;
    bool     isMavlinkInjection = false;
    bool     isGpsSpoofing = false;
    bool     isDos = false;
};

// =============================================================================
// MTD Action 메시지 — RL Agent → MTD Engine (논문 Table IV)
// =============================================================================
class MtdAction extends inet::FieldsChunk
{
    // 논문 Eq.2: ã_t^(i) = (a_t^(i) + 1) / 2, ã ∈ [0,1]
    // Table IV: θ_i (threshold), c_i (cost), α_i (effect weight)
    double   shuffleIntensity;       // ã^(1): θ=0.25, c=0.05, α=0.35
    double   portHopIntensity;       // ã^(2): θ=0.35, c=0.03, α=0.20
    double   decoyIntensity;         // ã^(3): θ=0.40, c=0.02, α=0.15
    double   blacklistIntensity;     // ã^(4): θ=0.60, c=0.02, α=0.10
    double   swapIntensity;          // ã^(5): θ=0.30, c=0.05, α=0.45
    double   blacklistDuration;      // ã^(6): δ_t = ã^(6) × 50 steps
    double   swapTarget;             // ã^(7): critical↔non-critical if > 0.5

    // 논문 Eq.13: p_def 계산 결과
    double   defenseProbability;     // p_def
    double   cdi;                    // Eq.6: CDI
    double   redundancy;             // Eq.7: R

    // 논문 Eq.3: C_t = Σ c_i · ã_t^(i), i ∈ E_t
    double   totalCost;

    int      attackerLevel;          // 논문 Table VI: ℓ ∈ {0,...,4}
};
