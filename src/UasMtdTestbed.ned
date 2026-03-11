
// =============================================================================
// UasMtdTestbed.ned — UAS MTD 시뮬레이션 네트워크 토폴로지
// =============================================================================
// 파일 위치: drone_mtd_sim/src/UasMtdTestbed.ned
//
// 변경 이력:
//   v1.0: UdpBasicApp 기반 기본 토폴로지
//         SimpleGeographicCoordinateSystem 추가 (OSG 없이 동작)
//
// 논문 대응:
//   - Section IV-A-2: 테스트베드 컴포넌트 (Table V IP 매핑)
//   - Fig.1: UAS MTD 아키텍처 (FC ↔ CC ↔ GCS ↔ HoneyDrone)
//   - Table IX: 4-전략 실험 (NoDefense / StaticMTD / HeuristicCTI / RLCTI)
//
// MAVSIMNET 의존성:
//   - SimpleGeographicCoordinateSystem: OSG 없이 위경도 좌표계 제공
//   - INET AdhocHost: 802.11 Ad-hoc Wi-Fi 노드
// =============================================================================

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;
import inet.node.inet.AdhocHost;
import inet.common.geometry.common.SimpleGeographicCoordinateSystem;

// =============================================================================
// UasMtdTestbed
// =============================================================================
// 노드 구성 (논문 Table V):
//   flightController    10.13.0.2  — 실제 FC (ArduPilot SITL 연동)
//   companionComputer   10.13.0.3  — 텔레메트리 릴레이 (SITL 추종)
//   groundStation       10.13.0.4  — GCS (고정, MAVLink 수신)
//   simulator           10.13.0.5  — ArduPilot SITL 소켓 브리지
//   decoyGateway        10.13.0.7  — MTD DNAT 게이트웨이
//   honeyDrone[0]       10.13.0.100 — 기만 드론 1 (sysId=101)
//   honeyDrone[1]       10.13.0.101 — 기만 드론 2 (sysId=102)
//   edgeGateway         10.13.0.254 — 경계 게이트웨이
//   attacker            10.13.0.200 — 공격자 노드
// =============================================================================
network UasMtdTestbed
{
    parameters:
        int numDecoyDrones = default(2);
        @display("bgb=900,700;bgi=background/terrain,s");

    submodules:
        // ── 인프라 ──
        configurator: Ipv4NetworkConfigurator {
            @display("p=50,30;is=s");
        }
        radioMedium: Ieee80211ScalarRadioMedium {
            @display("p=50,80;is=s");
        }

        // ── MAVSIMNET 좌표계 (OSG 없이 동작하는 경량 모듈) ──
        // showcases/wireless/omnetpp.ini 참조: coordinateSystemModule = "coordinateSystem"
        coordinateSystem: SimpleGeographicCoordinateSystem {
            @display("p=50,130;is=s");
            // 경기대 중심 좌표 (논문 mimicLat/mimicLon 기준)
            sceneLatitude  = 37.3001deg;
            sceneLongitude = 127.0366deg;
        }

        // ── FC (Flight Controller) — MAVSIMNET ArduPilot SITL 연동 ──
        // 실제 MAVLink 텔레메트리(GPS/ATTITUDE)를 mobility로 반영
        flightController: AdhocHost {
            @display("p=400,200;i=device/drone");
        }

        // ── CC (Companion Computer) — FC 위치를 반경 오프셋으로 추종 ──
        companionComputer: AdhocHost {
            @display("p=300,300;i=device/pc");
        }

        // ── GCS (Ground Control Station) — 고정 ──
        groundStation: AdhocHost {
            @display("p=400,550;i=device/antennatower");
        }

        // ── SIM (ArduPilot SITL 소켓 브리지) ──
        // TCP 5760 ↔ OMNeT++ UdpBasicApp 브리지 역할
        simulator: AdhocHost {
            @display("p=500,300;i=device/server");
        }

        // ── DecoyGW (MTD DNAT 게이트웨이) ──
        decoyGateway: AdhocHost {
            @display("p=200,400;i=device/router");
        }

        // ── HoneyDrone (기만 드론 어레이) ──
        // 논문 Table V: sysId=101,102, 가짜 HEARTBEAT/GPS/ATTITUDE 전송
        honeyDrone[numDecoyDrones]: AdhocHost {
            @display("p=600,350,c,120;i=device/drone2");
        }

        // ── EdgeGW (네트워크 경계, iptables MTD_DNAT 체인) ──
        edgeGateway: AdhocHost {
            @display("p=750,250;i=device/switch");
        }

        // ── Attacker ──
        // 논문 Table VI: L0~L4 프로파일, 공격 상태 전이 Fig.5
        attacker: AdhocHost {
            @display("p=750,450;i=device/laptop;is=n");
        }
}
