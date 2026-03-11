#include "MavlinkApp.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/Packet.h"
#include <cmath>
using namespace inet;
Define_Module(MavlinkApp);

void MavlinkApp::initialize(int stage) {
    ApplicationBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        role=par("role").stdstringValue(); sysId=par("sysId"); compId=par("compId");
        destPort=par("destPort"); destAddress=par("destAddress").stdstringValue();
        heartbeatInterval=par("heartbeatInterval"); telemetryInterval=par("telemetryInterval");
        commandInterval=par("commandInterval"); fidelityLevel=par("fidelityLevel");
        responseDelay=par("responseDelay"); mimicLat=par("mimicLat"); mimicLon=par("mimicLon");
        attackerLevel=par("attackerLevel"); attackStartTime=par("attackStartTime");
        attackRate=par("attackRate"); attackType=par("attackType").stdstringValue();
        stealthRatio=par("stealthRatio"); defenseProbability=par("initialDefenseProbability");
        mavlinkSentSignal=registerSignal("mavlinkSent");
        mavlinkReceivedSignal=registerSignal("mavlinkReceived");
        attackPacketSentSignal=registerSignal("attackPacketSent");
        honeyDroneLuredSignal=registerSignal("honeyDroneLured");
        breachAttemptSignal=registerSignal("breachAttempt");
        defenseSuccessSignal=registerSignal("defenseSuccess");
    }
}

void MavlinkApp::handleStartOperation(LifecycleOperation *op) {
    socket.setOutputGate(gate("socketOut"));
    socket.bind(destPort>0?destPort:14550);
    socket.setCallback(this);
    heartbeatTimer=new cMessage("heartbeat");
    scheduleAt(simTime()+uniform(0.5,1.5),heartbeatTimer);
    if(role=="fc"||role=="honey_drone"){
        telemetryTimer=new cMessage("telemetry");
        scheduleAt(simTime()+uniform(1.0,2.0),telemetryTimer);
    }
    if(role=="attacker"){
        attackTimer=new cMessage("attack");
        scheduleAt(simTime()+attackStartTime,attackTimer);
    }
}

void MavlinkApp::handleMessageWhenUp(cMessage *msg) {
    if(msg->isSelfMessage()){
        if(role=="fc") handleAsFC(msg);
        else if(role=="cc") handleAsCC(msg);
        else if(role=="gcs") handleAsGCS(msg);
        else if(role=="honey_drone") handleAsHoneyDrone(msg);
        else if(role=="attacker") handleAsAttacker(msg);
        else if(msg==heartbeatTimer){
            Packet *pkt=createHeartbeat();
            if(!destAddress.empty()) socket.sendTo(pkt,L3AddressResolver().resolve(destAddress.c_str()),destPort);
            else delete pkt;
            scheduleAt(simTime()+heartbeatInterval,heartbeatTimer);
        }
    } else if(msg->arrivedOn("socketIn")) socket.processMessage(msg);
    else delete msg;
}

void MavlinkApp::handleAsFC(cMessage *msg) {
    if(msg==heartbeatTimer){
        Packet *pkt=createHeartbeat();
        socket.sendTo(pkt,L3AddressResolver().resolve("10.13.0.4"),14550);
        sentCount++; emit(mavlinkSentSignal,(long)sentCount);
        scheduleAt(simTime()+heartbeatInterval,heartbeatTimer);
    } else if(msg==telemetryTimer){
        socket.sendTo(createGpsRawInt(),L3AddressResolver().resolve("10.13.0.3"),14550);
        socket.sendTo(createAttitude(),L3AddressResolver().resolve("10.13.0.3"),14550);
        sentCount+=2; emit(mavlinkSentSignal,(long)sentCount);
        scheduleAt(simTime()+telemetryInterval,telemetryTimer);
    }
}

void MavlinkApp::handleAsCC(cMessage *msg) {
    if(msg==heartbeatTimer){
        socket.sendTo(createHeartbeat(),L3AddressResolver().resolve("10.13.0.4"),14550);
        sentCount++; emit(mavlinkSentSignal,(long)sentCount);
        scheduleAt(simTime()+heartbeatInterval,heartbeatTimer);
    }
}

void MavlinkApp::handleAsGCS(cMessage *msg) {
    if(msg==heartbeatTimer){
        socket.sendTo(createCommandLong(1,176),L3AddressResolver().resolve("10.13.0.2"),14550);
        sentCount++; emit(mavlinkSentSignal,(long)sentCount);
        scheduleAt(simTime()+commandInterval,heartbeatTimer);
    }
}

void MavlinkApp::handleAsHoneyDrone(cMessage *msg) {
    if(msg==heartbeatTimer){
        socket.sendTo(createHeartbeat(),L3AddressResolver().resolve("10.13.0.200"),14550);
        sentCount++; scheduleAt(simTime()+heartbeatInterval,heartbeatTimer);
    } else if(msg==telemetryTimer&&fidelityLevel>=2){
        socket.sendTo(createGpsRawInt(),L3AddressResolver().resolve("10.13.0.200"),14550);
        sentCount++; scheduleAt(simTime()+telemetryInterval,telemetryTimer);
    }
}

void MavlinkApp::handleAsAttacker(cMessage *msg) {
    if(msg==attackTimer){
        bool isMalicious=(uniform(0,1)>stealthRatio);
        Packet *pkt;
        if(isMalicious){
            if(attackType=="gps_spoof") pkt=createGpsRawInt();
            else if(attackType=="hijack") pkt=createCommandLong(1,176);
            else pkt=createHeartbeat();
            socket.sendTo(pkt,L3AddressResolver().resolve("10.13.0.2"),14550);
            attackPacketCount++; emit(attackPacketSentSignal,(long)attackPacketCount);
        } else {
            socket.sendTo(createHeartbeat(),L3AddressResolver().resolve("10.13.0.2"),14550);
        }
        if(checkDefenseSuccess()){
            currentPhase=PHASE_DEFENDED; emit(defenseSuccessSignal,1L); currentPhase=PHASE_INITIAL;
        } else {
            advanceAttackPhase();
            if(currentPhase==PHASE_BREACH){ emit(breachAttemptSignal,1L); currentPhase=PHASE_INITIAL; }
        }
        scheduleAt(simTime()+attackRate,attackTimer);
    }
}

void MavlinkApp::advanceAttackPhase() {
    const AttackerProfile &p=ATTACKER_PROFILES[std::min(attackerLevel,4)];
    double r=uniform(0,1);
    switch(currentPhase){
        case PHASE_INITIAL:   currentPhase=PHASE_RECON; break;
        case PHASE_RECON:     if(r<p.p_disc)    currentPhase=PHASE_DISCOVERY; break;
        case PHASE_DISCOVERY: if(r<p.p_exploit) currentPhase=PHASE_EXPLOIT;   break;
        case PHASE_EXPLOIT:   if(r<p.p_exploit*0.5) currentPhase=PHASE_BREACH; break;
        default: break;
    }
}

bool MavlinkApp::checkDefenseSuccess() { return uniform(0,1)<defenseProbability; }

double MavlinkApp::computeDefenseProbability(double cdi, double redundancy) {
    double p=(P_BASE+BETA_D*cdi+BETA_R*redundancy)*ATTACKER_PROFILES[std::min(attackerLevel,4)].kappa;
    return std::min(1.0,std::max(0.10,p));
}

Packet *MavlinkApp::createHeartbeat() {
    auto pl=makeShared<MavlinkPacket>();
    pl->setMessageId(MAVLINK_HEARTBEAT); pl->setSystemId(sysId); pl->setComponentId(compId);
    pl->setSequence(sequence++&0xFF); pl->setMavType(2); pl->setAutopilotType(3);
    pl->setBaseMode(0x80); pl->setSystemStatus(4);
    pl->setSenderRole(role=="fc"?ROLE_FC:role=="honey_drone"?ROLE_HONEY_DRONE:role=="attacker"?ROLE_ATTACKER:ROLE_CC);
    pl->setIsFromHoneyDrone(role=="honey_drone"); pl->setCreationTime(simTime()); pl->setChunkLength(B(17));
    return new Packet("MAVLink_HEARTBEAT",pl);
}

Packet *MavlinkApp::createGpsRawInt() {
    auto pl=makeShared<MavlinkPacket>();
    pl->setMessageId(MAVLINK_GPS_RAW_INT); pl->setSystemId(sysId); pl->setSequence(sequence++&0xFF);
    double t=simTime().dbl();
    double bLat=(role=="honey_drone")?mimicLat:37.3001;
    double bLon=(role=="honey_drone")?mimicLon:127.0366;
    pl->setLatitude((bLat+0.0001*sin(t*0.1))*1e7);
    pl->setLongitude((bLon+0.0001*cos(t*0.1))*1e7);
    pl->setAltitude(50000+500*sin(t*0.05)); pl->setFixType(3);
    pl->setSatellitesVisible(intuniform(8,14)); pl->setGroundspeed(intuniform(200,500));
    if(role=="attacker"&&attackType=="gps_spoof"){
        pl->setIsSpoofed(true); pl->setAttackerLevel(attackerLevel);
        pl->setLatitude((bLat+0.01)*1e7); pl->setLongitude((bLon+0.01)*1e7);
    }
    pl->setIsFromHoneyDrone(role=="honey_drone");
    pl->setSenderRole(role=="attacker"?ROLE_ATTACKER:role=="honey_drone"?ROLE_HONEY_DRONE:ROLE_FC);
    pl->setCreationTime(simTime()); pl->setChunkLength(B(52));
    return new Packet("MAVLink_GPS_RAW_INT",pl);
}

Packet *MavlinkApp::createAttitude() {
    auto pl=makeShared<MavlinkPacket>();
    pl->setMessageId(MAVLINK_ATTITUDE); pl->setSystemId(sysId); pl->setSequence(sequence++&0xFF);
    double t=simTime().dbl();
    pl->setRoll(sin(t*0.3)*0.05); pl->setPitch(cos(t*0.3)*0.05); pl->setYaw(fmod(t*0.2,2*M_PI));
    pl->setIsFromHoneyDrone(role=="honey_drone"); pl->setCreationTime(simTime()); pl->setChunkLength(B(36));
    return new Packet("MAVLink_ATTITUDE",pl);
}

Packet *MavlinkApp::createCommandLong(int targetSys, int cmd) {
    auto pl=makeShared<MavlinkPacket>();
    pl->setMessageId(MAVLINK_COMMAND_LONG); pl->setSystemId(sysId); pl->setSequence(sequence++&0xFF);
    pl->setTargetSystem(targetSys); pl->setTargetComponent(1); pl->setCommand(cmd); pl->setParam1(1.0);
    if(role=="attacker"){ pl->setIsInjected(true); pl->setAttackerLevel(attackerLevel); }
    pl->setCreationTime(simTime()); pl->setChunkLength(B(45));
    return new Packet("MAVLink_COMMAND_LONG",pl);
}

void MavlinkApp::socketDataArrived(UdpSocket *s, Packet *packet) {
    recvCount++; emit(mavlinkReceivedSignal,(long)recvCount);
    auto mc=packet->peekAtFront<MavlinkPacket>();
    if(role=="honey_drone"&&mc->getAttackerLevel()>=0){ luredCount++; emit(honeyDroneLuredSignal,(long)luredCount); }
    delete packet;
}
void MavlinkApp::socketErrorArrived(UdpSocket *s, Indication *i) { delete i; }
void MavlinkApp::socketClosed(UdpSocket *s) {}

void MavlinkApp::handleStopOperation(LifecycleOperation *op) {
    socket.close();
    cancelAndDelete(heartbeatTimer); heartbeatTimer=nullptr;
    cancelAndDelete(telemetryTimer); telemetryTimer=nullptr;
    cancelAndDelete(attackTimer);    attackTimer=nullptr;
}
void MavlinkApp::handleCrashOperation(LifecycleOperation *op) { socket.destroy(); }

void MavlinkApp::finish() {
    recordScalar("sentPackets",sentCount); recordScalar("recvPackets",recvCount);
    recordScalar("attackPackets",attackPacketCount); recordScalar("luredPackets",luredCount);
}
