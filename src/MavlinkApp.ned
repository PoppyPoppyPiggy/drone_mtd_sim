
// =============================================================================
// MavlinkApp.ned — MAVLink v2 어플리케이션 모듈 정의
// =============================================================================
// 파일 위치: drone_mtd_sim/src/mavlink/MavlinkApp.ned
//
// 논문 대응:
//   - Section IV-A-2: 테스트베드 컴포넌트별 역할
//   - Table V: 포트/프로토콜/공격 단계 매핑
//   - Table IV: MTD 액션 설정
//   - Table VI: 공격자 프로파일 (L0~L4)
//   - Table XIV: 45D Feature Extraction
//   - Fig.5: 상태 전이 모델 (S0~S5)
//
// 역할별 동작:
//   FC:          HEARTBEAT(1Hz) + GPS(10Hz) + ATTITUDE(10Hz) → GCS
//   CC:          MAVLink 릴레이 (FC↔GCS), 텔레메트리 포워딩
//   GCS:         MAVLink 수신 + 명령 전송 (COMMAND_LONG)
//   HoneyDrone:  가짜 HEARTBEAT + GPS → 공격자 유인 (Fidelity Level)
//   Attacker:    Recon → Discovery → Exploit → Breach (Fig.5 S0~S4)
//                stealth_ratio 파라미터로 은밀 공격 모델링
// =============================================================================


import inet.applications.contract.IApp;

simple MavlinkApp like IApp
{
    parameters:
        // ── 노드 식별 ──
        string role @enum("fc","cc","gcs","sim","decoy_gw","honey_drone","attacker","edge_gw") = default("cc");
        int sysId;                   // MAVLink system ID (논문: systemId)
        int compId = default(1);     // MAVLink component ID

        // ── MAVLink 메시지 전송 간격 ──
        // 논문 Section IV-A-2: "UDP 14550" MAVLink 통신
        double heartbeatInterval @unit(s) = default(1s);       // 1Hz (표준)
        double telemetryInterval @unit(s) = default(0.1s);     // 10Hz GPS/ATTITUDE
        double commandInterval @unit(s) = default(0.5s);       // GCS 명령 주기
        int    destPort = default(14550);                       // 논문 Table V
        string destAddress = default("");

        // ── HoneyDrone 기만 파라미터 ──
        // 논문 Table V: "Heartbeat logged" — Recon → lure
        int    fidelityLevel = default(2);
        //   1: HEARTBEAT + SYS_STATUS only
        //   2: + GPS_RAW_INT + ATTITUDE + GLOBAL_POSITION_INT
        //   3: + PARAM_VALUE + COMMAND_ACK 응답
        double responseDelay @unit(s) = default(0.05s);
        double mimicLat = default(37.3001);    // 모방 위치 (경기대)
        double mimicLon = default(127.0366);

        // ── 공격자 파라미터 (논문 Table VI) ──
        // κ_ℓ = 1 - 0.08ℓ
        int    attackerLevel = default(2);      // L0~L4
        double attackStartTime @unit(s) = default(30s);
        double attackRate @unit(s) = default(0.1s);  // 공격 패킷 전송 간격
        string attackType @enum("none","scan","flood","gps_spoof","mavlink_inject","hijack","wifi_deauth") = default("none");

        // 논문 Fig.5: 상태 전이 확률
        // p_disc, p_exploit은 attackerLevel에 따라 내부 결정 (Table VI)
        double stealthRatio = default(0.0);    // 정상 트래픽 중 공격 비율

        // ── MTD 효과 수신 (RL Agent → MavlinkApp) ──
        // 논문 Eq.13: p_def
        double initialDefenseProbability = default(0.25);  // p_base (논문 Table XIII)
        double cdiWeight = default(0.15);      // β_D (논문 Table XIII)
        double redundancyWeight = default(0.10); // β_R (논문 Table XIII)

        // ── 통계 수집 ──
        @signal[mavlinkSent](type=long);
        @signal[mavlinkReceived](type=long);
        @signal[attackPacketSent](type=long);
        @signal[honeyDroneLured](type=long);
        @signal[breachAttempt](type=long);
        @signal[defenseSuccess](type=long);

        @statistic[sentCount](source=mavlinkSent; record=count,vector);
        @statistic[recvCount](source=mavlinkReceived; record=count,vector);
        @statistic[attackCount](source=attackPacketSent; record=count,vector);
        @statistic[luredCount](source=honeyDroneLured; record=count,vector);
        @statistic[breachCount](source=breachAttempt; record=count,vector);
        @statistic[defenseCount](source=defenseSuccess; record=count,vector);

        @display("i=block/app");

    gates:
        input socketIn;
        output socketOut;
}
