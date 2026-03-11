#ifndef __DRONEMTD_MAVLINKAPP_H
#define __DRONEMTD_MAVLINKAPP_H

#include <omnetpp.h>
#include "inet/applications/base/ApplicationBase.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "MavlinkMsg_m.h"

using namespace omnetpp;
using namespace inet;


struct AttackerProfile { int level; double p_disc, p_exploit, kappa; const char* name; };
static const AttackerProfile ATTACKER_PROFILES[] = {
    {0,0.15,0.08,1.00,"Script Kiddie"},{1,0.25,0.12,0.92,"Hobbyist"},
    {2,0.35,0.20,0.84,"Professional"},{3,0.50,0.30,0.76,"Expert"},{4,0.65,0.40,0.68,"APT"},
};
struct MtdActionConfig { int idx; double theta,cost,alpha; const char* name; };
static const MtdActionConfig MTD_ACTIONS[] = {
    {0,0.25,0.05,0.35,"shuffle"},{1,0.35,0.03,0.20,"port_hop"},
    {2,0.40,0.02,0.15,"decoy"},{3,0.60,0.02,0.10,"blacklist"},{4,0.30,0.05,0.45,"swap"},
};
static const double P_BASE=0.25,BETA_D=0.15,BETA_R=0.10,GAMMA_DECAY=0.7;
static const int WINDOW_W=3;

class MavlinkApp : public ApplicationBase, public UdpSocket::ICallback {
  protected:
    std::string role,destAddress,attackType;
    int sysId,compId,destPort,fidelityLevel,attackerLevel;
    simtime_t heartbeatInterval,telemetryInterval,commandInterval,responseDelay,attackStartTime,attackRate;
    double mimicLat,mimicLon,stealthRatio,defenseProbability;
    UdpSocket socket;
    cMessage *heartbeatTimer=nullptr,*telemetryTimer=nullptr,*attackTimer=nullptr;
    int sequence=0,sentCount=0,recvCount=0,attackPacketCount=0,luredCount=0;
    int currentPhase=PHASE_INITIAL,scannedPorts=0,discoveredServices=0;
    simsignal_t mavlinkSentSignal,mavlinkReceivedSignal,attackPacketSentSignal,honeyDroneLuredSignal,breachAttemptSignal,defenseSuccessSignal;
  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessageWhenUp(cMessage *msg) override;
    virtual void finish() override;
    virtual void handleStartOperation(LifecycleOperation *op) override;
    virtual void handleStopOperation(LifecycleOperation *op) override;
    virtual void handleCrashOperation(LifecycleOperation *op) override;
    virtual void socketDataArrived(UdpSocket *s, Packet *p) override;
    virtual void socketErrorArrived(UdpSocket *s, Indication *i) override;
    virtual void socketClosed(UdpSocket *s) override;
    Packet *createHeartbeat();
    Packet *createGpsRawInt();
    Packet *createAttitude();
    Packet *createCommandLong(int targetSys, int cmd);
    void handleAsFC(cMessage *msg);
    void handleAsCC(cMessage *msg);
    void handleAsGCS(cMessage *msg);
    void handleAsHoneyDrone(cMessage *msg);
    void handleAsAttacker(cMessage *msg);
    void advanceAttackPhase();
    bool checkDefenseSuccess();
    double computeDefenseProbability(double cdi, double redundancy);
};
#endif
