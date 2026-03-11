//
// Generated file, do not edit! Created by opp_msgtool 6.0 from MavlinkMsg.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "MavlinkMsg_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp

Register_Enum(MavlinkMsgType, (MavlinkMsgType::MAVLINK_HEARTBEAT, MavlinkMsgType::MAVLINK_SYS_STATUS, MavlinkMsgType::MAVLINK_SET_MODE, MavlinkMsgType::MAVLINK_PARAM_VALUE, MavlinkMsgType::MAVLINK_PARAM_SET, MavlinkMsgType::MAVLINK_GPS_RAW_INT, MavlinkMsgType::MAVLINK_ATTITUDE, MavlinkMsgType::MAVLINK_GLOBAL_POS_INT, MavlinkMsgType::MAVLINK_MISSION_ITEM, MavlinkMsgType::MAVLINK_COMMAND_LONG, MavlinkMsgType::MAVLINK_COMMAND_ACK, MavlinkMsgType::MAVLINK_STATUSTEXT));

Register_Enum(DroneRole, (DroneRole::ROLE_FC, DroneRole::ROLE_CC, DroneRole::ROLE_GCS, DroneRole::ROLE_SIM, DroneRole::ROLE_DECOY_GW, DroneRole::ROLE_HONEY_DRONE, DroneRole::ROLE_ATTACKER, DroneRole::ROLE_EDGE_GW));

Register_Enum(AttackPhase, (AttackPhase::PHASE_INITIAL, AttackPhase::PHASE_RECON, AttackPhase::PHASE_DISCOVERY, AttackPhase::PHASE_EXPLOIT, AttackPhase::PHASE_BREACH, AttackPhase::PHASE_DEFENDED));

Register_Class(MavlinkPacket)

MavlinkPacket::MavlinkPacket() : ::inet::FieldsChunk()
{
}

MavlinkPacket::MavlinkPacket(const MavlinkPacket& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

MavlinkPacket::~MavlinkPacket()
{
}

MavlinkPacket& MavlinkPacket::operator=(const MavlinkPacket& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void MavlinkPacket::copy(const MavlinkPacket& other)
{
    this->magic = other.magic;
    this->payloadLength = other.payloadLength;
    this->incompatFlags = other.incompatFlags;
    this->compatFlags = other.compatFlags;
    this->sequence = other.sequence;
    this->systemId = other.systemId;
    this->componentId = other.componentId;
    this->messageId = other.messageId;
    this->senderRole = other.senderRole;
    this->attackPhase = other.attackPhase;
    this->isSpoofed_ = other.isSpoofed_;
    this->isInjected_ = other.isInjected_;
    this->isFromHoneyDrone_ = other.isFromHoneyDrone_;
    this->attackerLevel = other.attackerLevel;
    this->mavType = other.mavType;
    this->autopilotType = other.autopilotType;
    this->baseMode = other.baseMode;
    this->systemStatus = other.systemStatus;
    this->fixType = other.fixType;
    this->latitude = other.latitude;
    this->longitude = other.longitude;
    this->altitude = other.altitude;
    this->groundspeed = other.groundspeed;
    this->satellitesVisible = other.satellitesVisible;
    this->roll = other.roll;
    this->pitch = other.pitch;
    this->yaw = other.yaw;
    this->targetSystem = other.targetSystem;
    this->targetComponent = other.targetComponent;
    this->command = other.command;
    this->param1 = other.param1;
    this->param2 = other.param2;
    this->batteryVoltage = other.batteryVoltage;
    this->batteryRemaining = other.batteryRemaining;
    this->creationTime = other.creationTime;
}

void MavlinkPacket::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->magic);
    doParsimPacking(b,this->payloadLength);
    doParsimPacking(b,this->incompatFlags);
    doParsimPacking(b,this->compatFlags);
    doParsimPacking(b,this->sequence);
    doParsimPacking(b,this->systemId);
    doParsimPacking(b,this->componentId);
    doParsimPacking(b,this->messageId);
    doParsimPacking(b,this->senderRole);
    doParsimPacking(b,this->attackPhase);
    doParsimPacking(b,this->isSpoofed_);
    doParsimPacking(b,this->isInjected_);
    doParsimPacking(b,this->isFromHoneyDrone_);
    doParsimPacking(b,this->attackerLevel);
    doParsimPacking(b,this->mavType);
    doParsimPacking(b,this->autopilotType);
    doParsimPacking(b,this->baseMode);
    doParsimPacking(b,this->systemStatus);
    doParsimPacking(b,this->fixType);
    doParsimPacking(b,this->latitude);
    doParsimPacking(b,this->longitude);
    doParsimPacking(b,this->altitude);
    doParsimPacking(b,this->groundspeed);
    doParsimPacking(b,this->satellitesVisible);
    doParsimPacking(b,this->roll);
    doParsimPacking(b,this->pitch);
    doParsimPacking(b,this->yaw);
    doParsimPacking(b,this->targetSystem);
    doParsimPacking(b,this->targetComponent);
    doParsimPacking(b,this->command);
    doParsimPacking(b,this->param1);
    doParsimPacking(b,this->param2);
    doParsimPacking(b,this->batteryVoltage);
    doParsimPacking(b,this->batteryRemaining);
    doParsimPacking(b,this->creationTime);
}

void MavlinkPacket::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->magic);
    doParsimUnpacking(b,this->payloadLength);
    doParsimUnpacking(b,this->incompatFlags);
    doParsimUnpacking(b,this->compatFlags);
    doParsimUnpacking(b,this->sequence);
    doParsimUnpacking(b,this->systemId);
    doParsimUnpacking(b,this->componentId);
    doParsimUnpacking(b,this->messageId);
    doParsimUnpacking(b,this->senderRole);
    doParsimUnpacking(b,this->attackPhase);
    doParsimUnpacking(b,this->isSpoofed_);
    doParsimUnpacking(b,this->isInjected_);
    doParsimUnpacking(b,this->isFromHoneyDrone_);
    doParsimUnpacking(b,this->attackerLevel);
    doParsimUnpacking(b,this->mavType);
    doParsimUnpacking(b,this->autopilotType);
    doParsimUnpacking(b,this->baseMode);
    doParsimUnpacking(b,this->systemStatus);
    doParsimUnpacking(b,this->fixType);
    doParsimUnpacking(b,this->latitude);
    doParsimUnpacking(b,this->longitude);
    doParsimUnpacking(b,this->altitude);
    doParsimUnpacking(b,this->groundspeed);
    doParsimUnpacking(b,this->satellitesVisible);
    doParsimUnpacking(b,this->roll);
    doParsimUnpacking(b,this->pitch);
    doParsimUnpacking(b,this->yaw);
    doParsimUnpacking(b,this->targetSystem);
    doParsimUnpacking(b,this->targetComponent);
    doParsimUnpacking(b,this->command);
    doParsimUnpacking(b,this->param1);
    doParsimUnpacking(b,this->param2);
    doParsimUnpacking(b,this->batteryVoltage);
    doParsimUnpacking(b,this->batteryRemaining);
    doParsimUnpacking(b,this->creationTime);
}

uint8_t MavlinkPacket::getMagic() const
{
    return this->magic;
}

void MavlinkPacket::setMagic(uint8_t magic)
{
    handleChange();
    this->magic = magic;
}

uint8_t MavlinkPacket::getPayloadLength() const
{
    return this->payloadLength;
}

void MavlinkPacket::setPayloadLength(uint8_t payloadLength)
{
    handleChange();
    this->payloadLength = payloadLength;
}

uint8_t MavlinkPacket::getIncompatFlags() const
{
    return this->incompatFlags;
}

void MavlinkPacket::setIncompatFlags(uint8_t incompatFlags)
{
    handleChange();
    this->incompatFlags = incompatFlags;
}

uint8_t MavlinkPacket::getCompatFlags() const
{
    return this->compatFlags;
}

void MavlinkPacket::setCompatFlags(uint8_t compatFlags)
{
    handleChange();
    this->compatFlags = compatFlags;
}

uint8_t MavlinkPacket::getSequence() const
{
    return this->sequence;
}

void MavlinkPacket::setSequence(uint8_t sequence)
{
    handleChange();
    this->sequence = sequence;
}

uint8_t MavlinkPacket::getSystemId() const
{
    return this->systemId;
}

void MavlinkPacket::setSystemId(uint8_t systemId)
{
    handleChange();
    this->systemId = systemId;
}

uint8_t MavlinkPacket::getComponentId() const
{
    return this->componentId;
}

void MavlinkPacket::setComponentId(uint8_t componentId)
{
    handleChange();
    this->componentId = componentId;
}

int MavlinkPacket::getMessageId() const
{
    return this->messageId;
}

void MavlinkPacket::setMessageId(int messageId)
{
    handleChange();
    this->messageId = messageId;
}

int MavlinkPacket::getSenderRole() const
{
    return this->senderRole;
}

void MavlinkPacket::setSenderRole(int senderRole)
{
    handleChange();
    this->senderRole = senderRole;
}

int MavlinkPacket::getAttackPhase() const
{
    return this->attackPhase;
}

void MavlinkPacket::setAttackPhase(int attackPhase)
{
    handleChange();
    this->attackPhase = attackPhase;
}

bool MavlinkPacket::isSpoofed() const
{
    return this->isSpoofed_;
}

void MavlinkPacket::setIsSpoofed(bool isSpoofed)
{
    handleChange();
    this->isSpoofed_ = isSpoofed;
}

bool MavlinkPacket::isInjected() const
{
    return this->isInjected_;
}

void MavlinkPacket::setIsInjected(bool isInjected)
{
    handleChange();
    this->isInjected_ = isInjected;
}

bool MavlinkPacket::isFromHoneyDrone() const
{
    return this->isFromHoneyDrone_;
}

void MavlinkPacket::setIsFromHoneyDrone(bool isFromHoneyDrone)
{
    handleChange();
    this->isFromHoneyDrone_ = isFromHoneyDrone;
}

int MavlinkPacket::getAttackerLevel() const
{
    return this->attackerLevel;
}

void MavlinkPacket::setAttackerLevel(int attackerLevel)
{
    handleChange();
    this->attackerLevel = attackerLevel;
}

int MavlinkPacket::getMavType() const
{
    return this->mavType;
}

void MavlinkPacket::setMavType(int mavType)
{
    handleChange();
    this->mavType = mavType;
}

int MavlinkPacket::getAutopilotType() const
{
    return this->autopilotType;
}

void MavlinkPacket::setAutopilotType(int autopilotType)
{
    handleChange();
    this->autopilotType = autopilotType;
}

int MavlinkPacket::getBaseMode() const
{
    return this->baseMode;
}

void MavlinkPacket::setBaseMode(int baseMode)
{
    handleChange();
    this->baseMode = baseMode;
}

int MavlinkPacket::getSystemStatus() const
{
    return this->systemStatus;
}

void MavlinkPacket::setSystemStatus(int systemStatus)
{
    handleChange();
    this->systemStatus = systemStatus;
}

int MavlinkPacket::getFixType() const
{
    return this->fixType;
}

void MavlinkPacket::setFixType(int fixType)
{
    handleChange();
    this->fixType = fixType;
}

double MavlinkPacket::getLatitude() const
{
    return this->latitude;
}

void MavlinkPacket::setLatitude(double latitude)
{
    handleChange();
    this->latitude = latitude;
}

double MavlinkPacket::getLongitude() const
{
    return this->longitude;
}

void MavlinkPacket::setLongitude(double longitude)
{
    handleChange();
    this->longitude = longitude;
}

double MavlinkPacket::getAltitude() const
{
    return this->altitude;
}

void MavlinkPacket::setAltitude(double altitude)
{
    handleChange();
    this->altitude = altitude;
}

double MavlinkPacket::getGroundspeed() const
{
    return this->groundspeed;
}

void MavlinkPacket::setGroundspeed(double groundspeed)
{
    handleChange();
    this->groundspeed = groundspeed;
}

int MavlinkPacket::getSatellitesVisible() const
{
    return this->satellitesVisible;
}

void MavlinkPacket::setSatellitesVisible(int satellitesVisible)
{
    handleChange();
    this->satellitesVisible = satellitesVisible;
}

double MavlinkPacket::getRoll() const
{
    return this->roll;
}

void MavlinkPacket::setRoll(double roll)
{
    handleChange();
    this->roll = roll;
}

double MavlinkPacket::getPitch() const
{
    return this->pitch;
}

void MavlinkPacket::setPitch(double pitch)
{
    handleChange();
    this->pitch = pitch;
}

double MavlinkPacket::getYaw() const
{
    return this->yaw;
}

void MavlinkPacket::setYaw(double yaw)
{
    handleChange();
    this->yaw = yaw;
}

int MavlinkPacket::getTargetSystem() const
{
    return this->targetSystem;
}

void MavlinkPacket::setTargetSystem(int targetSystem)
{
    handleChange();
    this->targetSystem = targetSystem;
}

int MavlinkPacket::getTargetComponent() const
{
    return this->targetComponent;
}

void MavlinkPacket::setTargetComponent(int targetComponent)
{
    handleChange();
    this->targetComponent = targetComponent;
}

int MavlinkPacket::getCommand() const
{
    return this->command;
}

void MavlinkPacket::setCommand(int command)
{
    handleChange();
    this->command = command;
}

double MavlinkPacket::getParam1() const
{
    return this->param1;
}

void MavlinkPacket::setParam1(double param1)
{
    handleChange();
    this->param1 = param1;
}

double MavlinkPacket::getParam2() const
{
    return this->param2;
}

void MavlinkPacket::setParam2(double param2)
{
    handleChange();
    this->param2 = param2;
}

int MavlinkPacket::getBatteryVoltage() const
{
    return this->batteryVoltage;
}

void MavlinkPacket::setBatteryVoltage(int batteryVoltage)
{
    handleChange();
    this->batteryVoltage = batteryVoltage;
}

int MavlinkPacket::getBatteryRemaining() const
{
    return this->batteryRemaining;
}

void MavlinkPacket::setBatteryRemaining(int batteryRemaining)
{
    handleChange();
    this->batteryRemaining = batteryRemaining;
}

omnetpp::simtime_t MavlinkPacket::getCreationTime() const
{
    return this->creationTime;
}

void MavlinkPacket::setCreationTime(omnetpp::simtime_t creationTime)
{
    handleChange();
    this->creationTime = creationTime;
}

class MavlinkPacketDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_magic,
        FIELD_payloadLength,
        FIELD_incompatFlags,
        FIELD_compatFlags,
        FIELD_sequence,
        FIELD_systemId,
        FIELD_componentId,
        FIELD_messageId,
        FIELD_senderRole,
        FIELD_attackPhase,
        FIELD_isSpoofed,
        FIELD_isInjected,
        FIELD_isFromHoneyDrone,
        FIELD_attackerLevel,
        FIELD_mavType,
        FIELD_autopilotType,
        FIELD_baseMode,
        FIELD_systemStatus,
        FIELD_fixType,
        FIELD_latitude,
        FIELD_longitude,
        FIELD_altitude,
        FIELD_groundspeed,
        FIELD_satellitesVisible,
        FIELD_roll,
        FIELD_pitch,
        FIELD_yaw,
        FIELD_targetSystem,
        FIELD_targetComponent,
        FIELD_command,
        FIELD_param1,
        FIELD_param2,
        FIELD_batteryVoltage,
        FIELD_batteryRemaining,
        FIELD_creationTime,
    };
  public:
    MavlinkPacketDescriptor();
    virtual ~MavlinkPacketDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MavlinkPacketDescriptor)

MavlinkPacketDescriptor::MavlinkPacketDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MavlinkPacket)), "inet::FieldsChunk")
{
    propertyNames = nullptr;
}

MavlinkPacketDescriptor::~MavlinkPacketDescriptor()
{
    delete[] propertyNames;
}

bool MavlinkPacketDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MavlinkPacket *>(obj)!=nullptr;
}

const char **MavlinkPacketDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MavlinkPacketDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MavlinkPacketDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 35+base->getFieldCount() : 35;
}

unsigned int MavlinkPacketDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_magic
        FD_ISEDITABLE,    // FIELD_payloadLength
        FD_ISEDITABLE,    // FIELD_incompatFlags
        FD_ISEDITABLE,    // FIELD_compatFlags
        FD_ISEDITABLE,    // FIELD_sequence
        FD_ISEDITABLE,    // FIELD_systemId
        FD_ISEDITABLE,    // FIELD_componentId
        FD_ISEDITABLE,    // FIELD_messageId
        FD_ISEDITABLE,    // FIELD_senderRole
        FD_ISEDITABLE,    // FIELD_attackPhase
        FD_ISEDITABLE,    // FIELD_isSpoofed
        FD_ISEDITABLE,    // FIELD_isInjected
        FD_ISEDITABLE,    // FIELD_isFromHoneyDrone
        FD_ISEDITABLE,    // FIELD_attackerLevel
        FD_ISEDITABLE,    // FIELD_mavType
        FD_ISEDITABLE,    // FIELD_autopilotType
        FD_ISEDITABLE,    // FIELD_baseMode
        FD_ISEDITABLE,    // FIELD_systemStatus
        FD_ISEDITABLE,    // FIELD_fixType
        FD_ISEDITABLE,    // FIELD_latitude
        FD_ISEDITABLE,    // FIELD_longitude
        FD_ISEDITABLE,    // FIELD_altitude
        FD_ISEDITABLE,    // FIELD_groundspeed
        FD_ISEDITABLE,    // FIELD_satellitesVisible
        FD_ISEDITABLE,    // FIELD_roll
        FD_ISEDITABLE,    // FIELD_pitch
        FD_ISEDITABLE,    // FIELD_yaw
        FD_ISEDITABLE,    // FIELD_targetSystem
        FD_ISEDITABLE,    // FIELD_targetComponent
        FD_ISEDITABLE,    // FIELD_command
        FD_ISEDITABLE,    // FIELD_param1
        FD_ISEDITABLE,    // FIELD_param2
        FD_ISEDITABLE,    // FIELD_batteryVoltage
        FD_ISEDITABLE,    // FIELD_batteryRemaining
        FD_ISEDITABLE,    // FIELD_creationTime
    };
    return (field >= 0 && field < 35) ? fieldTypeFlags[field] : 0;
}

const char *MavlinkPacketDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "magic",
        "payloadLength",
        "incompatFlags",
        "compatFlags",
        "sequence",
        "systemId",
        "componentId",
        "messageId",
        "senderRole",
        "attackPhase",
        "isSpoofed",
        "isInjected",
        "isFromHoneyDrone",
        "attackerLevel",
        "mavType",
        "autopilotType",
        "baseMode",
        "systemStatus",
        "fixType",
        "latitude",
        "longitude",
        "altitude",
        "groundspeed",
        "satellitesVisible",
        "roll",
        "pitch",
        "yaw",
        "targetSystem",
        "targetComponent",
        "command",
        "param1",
        "param2",
        "batteryVoltage",
        "batteryRemaining",
        "creationTime",
    };
    return (field >= 0 && field < 35) ? fieldNames[field] : nullptr;
}

int MavlinkPacketDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "magic") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "payloadLength") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "incompatFlags") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "compatFlags") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "sequence") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "systemId") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "componentId") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "messageId") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "senderRole") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "attackPhase") == 0) return baseIndex + 9;
    if (strcmp(fieldName, "isSpoofed") == 0) return baseIndex + 10;
    if (strcmp(fieldName, "isInjected") == 0) return baseIndex + 11;
    if (strcmp(fieldName, "isFromHoneyDrone") == 0) return baseIndex + 12;
    if (strcmp(fieldName, "attackerLevel") == 0) return baseIndex + 13;
    if (strcmp(fieldName, "mavType") == 0) return baseIndex + 14;
    if (strcmp(fieldName, "autopilotType") == 0) return baseIndex + 15;
    if (strcmp(fieldName, "baseMode") == 0) return baseIndex + 16;
    if (strcmp(fieldName, "systemStatus") == 0) return baseIndex + 17;
    if (strcmp(fieldName, "fixType") == 0) return baseIndex + 18;
    if (strcmp(fieldName, "latitude") == 0) return baseIndex + 19;
    if (strcmp(fieldName, "longitude") == 0) return baseIndex + 20;
    if (strcmp(fieldName, "altitude") == 0) return baseIndex + 21;
    if (strcmp(fieldName, "groundspeed") == 0) return baseIndex + 22;
    if (strcmp(fieldName, "satellitesVisible") == 0) return baseIndex + 23;
    if (strcmp(fieldName, "roll") == 0) return baseIndex + 24;
    if (strcmp(fieldName, "pitch") == 0) return baseIndex + 25;
    if (strcmp(fieldName, "yaw") == 0) return baseIndex + 26;
    if (strcmp(fieldName, "targetSystem") == 0) return baseIndex + 27;
    if (strcmp(fieldName, "targetComponent") == 0) return baseIndex + 28;
    if (strcmp(fieldName, "command") == 0) return baseIndex + 29;
    if (strcmp(fieldName, "param1") == 0) return baseIndex + 30;
    if (strcmp(fieldName, "param2") == 0) return baseIndex + 31;
    if (strcmp(fieldName, "batteryVoltage") == 0) return baseIndex + 32;
    if (strcmp(fieldName, "batteryRemaining") == 0) return baseIndex + 33;
    if (strcmp(fieldName, "creationTime") == 0) return baseIndex + 34;
    return base ? base->findField(fieldName) : -1;
}

const char *MavlinkPacketDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "uint8_t",    // FIELD_magic
        "uint8_t",    // FIELD_payloadLength
        "uint8_t",    // FIELD_incompatFlags
        "uint8_t",    // FIELD_compatFlags
        "uint8_t",    // FIELD_sequence
        "uint8_t",    // FIELD_systemId
        "uint8_t",    // FIELD_componentId
        "int",    // FIELD_messageId
        "int",    // FIELD_senderRole
        "int",    // FIELD_attackPhase
        "bool",    // FIELD_isSpoofed
        "bool",    // FIELD_isInjected
        "bool",    // FIELD_isFromHoneyDrone
        "int",    // FIELD_attackerLevel
        "int",    // FIELD_mavType
        "int",    // FIELD_autopilotType
        "int",    // FIELD_baseMode
        "int",    // FIELD_systemStatus
        "int",    // FIELD_fixType
        "double",    // FIELD_latitude
        "double",    // FIELD_longitude
        "double",    // FIELD_altitude
        "double",    // FIELD_groundspeed
        "int",    // FIELD_satellitesVisible
        "double",    // FIELD_roll
        "double",    // FIELD_pitch
        "double",    // FIELD_yaw
        "int",    // FIELD_targetSystem
        "int",    // FIELD_targetComponent
        "int",    // FIELD_command
        "double",    // FIELD_param1
        "double",    // FIELD_param2
        "int",    // FIELD_batteryVoltage
        "int",    // FIELD_batteryRemaining
        "omnetpp::simtime_t",    // FIELD_creationTime
    };
    return (field >= 0 && field < 35) ? fieldTypeStrings[field] : nullptr;
}

const char **MavlinkPacketDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MavlinkPacketDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MavlinkPacketDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MavlinkPacketDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MavlinkPacket'", field);
    }
}

const char *MavlinkPacketDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MavlinkPacketDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_magic: return ulong2string(pp->getMagic());
        case FIELD_payloadLength: return ulong2string(pp->getPayloadLength());
        case FIELD_incompatFlags: return ulong2string(pp->getIncompatFlags());
        case FIELD_compatFlags: return ulong2string(pp->getCompatFlags());
        case FIELD_sequence: return ulong2string(pp->getSequence());
        case FIELD_systemId: return ulong2string(pp->getSystemId());
        case FIELD_componentId: return ulong2string(pp->getComponentId());
        case FIELD_messageId: return long2string(pp->getMessageId());
        case FIELD_senderRole: return long2string(pp->getSenderRole());
        case FIELD_attackPhase: return long2string(pp->getAttackPhase());
        case FIELD_isSpoofed: return bool2string(pp->isSpoofed());
        case FIELD_isInjected: return bool2string(pp->isInjected());
        case FIELD_isFromHoneyDrone: return bool2string(pp->isFromHoneyDrone());
        case FIELD_attackerLevel: return long2string(pp->getAttackerLevel());
        case FIELD_mavType: return long2string(pp->getMavType());
        case FIELD_autopilotType: return long2string(pp->getAutopilotType());
        case FIELD_baseMode: return long2string(pp->getBaseMode());
        case FIELD_systemStatus: return long2string(pp->getSystemStatus());
        case FIELD_fixType: return long2string(pp->getFixType());
        case FIELD_latitude: return double2string(pp->getLatitude());
        case FIELD_longitude: return double2string(pp->getLongitude());
        case FIELD_altitude: return double2string(pp->getAltitude());
        case FIELD_groundspeed: return double2string(pp->getGroundspeed());
        case FIELD_satellitesVisible: return long2string(pp->getSatellitesVisible());
        case FIELD_roll: return double2string(pp->getRoll());
        case FIELD_pitch: return double2string(pp->getPitch());
        case FIELD_yaw: return double2string(pp->getYaw());
        case FIELD_targetSystem: return long2string(pp->getTargetSystem());
        case FIELD_targetComponent: return long2string(pp->getTargetComponent());
        case FIELD_command: return long2string(pp->getCommand());
        case FIELD_param1: return double2string(pp->getParam1());
        case FIELD_param2: return double2string(pp->getParam2());
        case FIELD_batteryVoltage: return long2string(pp->getBatteryVoltage());
        case FIELD_batteryRemaining: return long2string(pp->getBatteryRemaining());
        case FIELD_creationTime: return simtime2string(pp->getCreationTime());
        default: return "";
    }
}

void MavlinkPacketDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_magic: pp->setMagic(string2ulong(value)); break;
        case FIELD_payloadLength: pp->setPayloadLength(string2ulong(value)); break;
        case FIELD_incompatFlags: pp->setIncompatFlags(string2ulong(value)); break;
        case FIELD_compatFlags: pp->setCompatFlags(string2ulong(value)); break;
        case FIELD_sequence: pp->setSequence(string2ulong(value)); break;
        case FIELD_systemId: pp->setSystemId(string2ulong(value)); break;
        case FIELD_componentId: pp->setComponentId(string2ulong(value)); break;
        case FIELD_messageId: pp->setMessageId(string2long(value)); break;
        case FIELD_senderRole: pp->setSenderRole(string2long(value)); break;
        case FIELD_attackPhase: pp->setAttackPhase(string2long(value)); break;
        case FIELD_isSpoofed: pp->setIsSpoofed(string2bool(value)); break;
        case FIELD_isInjected: pp->setIsInjected(string2bool(value)); break;
        case FIELD_isFromHoneyDrone: pp->setIsFromHoneyDrone(string2bool(value)); break;
        case FIELD_attackerLevel: pp->setAttackerLevel(string2long(value)); break;
        case FIELD_mavType: pp->setMavType(string2long(value)); break;
        case FIELD_autopilotType: pp->setAutopilotType(string2long(value)); break;
        case FIELD_baseMode: pp->setBaseMode(string2long(value)); break;
        case FIELD_systemStatus: pp->setSystemStatus(string2long(value)); break;
        case FIELD_fixType: pp->setFixType(string2long(value)); break;
        case FIELD_latitude: pp->setLatitude(string2double(value)); break;
        case FIELD_longitude: pp->setLongitude(string2double(value)); break;
        case FIELD_altitude: pp->setAltitude(string2double(value)); break;
        case FIELD_groundspeed: pp->setGroundspeed(string2double(value)); break;
        case FIELD_satellitesVisible: pp->setSatellitesVisible(string2long(value)); break;
        case FIELD_roll: pp->setRoll(string2double(value)); break;
        case FIELD_pitch: pp->setPitch(string2double(value)); break;
        case FIELD_yaw: pp->setYaw(string2double(value)); break;
        case FIELD_targetSystem: pp->setTargetSystem(string2long(value)); break;
        case FIELD_targetComponent: pp->setTargetComponent(string2long(value)); break;
        case FIELD_command: pp->setCommand(string2long(value)); break;
        case FIELD_param1: pp->setParam1(string2double(value)); break;
        case FIELD_param2: pp->setParam2(string2double(value)); break;
        case FIELD_batteryVoltage: pp->setBatteryVoltage(string2long(value)); break;
        case FIELD_batteryRemaining: pp->setBatteryRemaining(string2long(value)); break;
        case FIELD_creationTime: pp->setCreationTime(string2simtime(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MavlinkPacket'", field);
    }
}

omnetpp::cValue MavlinkPacketDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_magic: return (omnetpp::intval_t)(pp->getMagic());
        case FIELD_payloadLength: return (omnetpp::intval_t)(pp->getPayloadLength());
        case FIELD_incompatFlags: return (omnetpp::intval_t)(pp->getIncompatFlags());
        case FIELD_compatFlags: return (omnetpp::intval_t)(pp->getCompatFlags());
        case FIELD_sequence: return (omnetpp::intval_t)(pp->getSequence());
        case FIELD_systemId: return (omnetpp::intval_t)(pp->getSystemId());
        case FIELD_componentId: return (omnetpp::intval_t)(pp->getComponentId());
        case FIELD_messageId: return pp->getMessageId();
        case FIELD_senderRole: return pp->getSenderRole();
        case FIELD_attackPhase: return pp->getAttackPhase();
        case FIELD_isSpoofed: return pp->isSpoofed();
        case FIELD_isInjected: return pp->isInjected();
        case FIELD_isFromHoneyDrone: return pp->isFromHoneyDrone();
        case FIELD_attackerLevel: return pp->getAttackerLevel();
        case FIELD_mavType: return pp->getMavType();
        case FIELD_autopilotType: return pp->getAutopilotType();
        case FIELD_baseMode: return pp->getBaseMode();
        case FIELD_systemStatus: return pp->getSystemStatus();
        case FIELD_fixType: return pp->getFixType();
        case FIELD_latitude: return pp->getLatitude();
        case FIELD_longitude: return pp->getLongitude();
        case FIELD_altitude: return pp->getAltitude();
        case FIELD_groundspeed: return pp->getGroundspeed();
        case FIELD_satellitesVisible: return pp->getSatellitesVisible();
        case FIELD_roll: return pp->getRoll();
        case FIELD_pitch: return pp->getPitch();
        case FIELD_yaw: return pp->getYaw();
        case FIELD_targetSystem: return pp->getTargetSystem();
        case FIELD_targetComponent: return pp->getTargetComponent();
        case FIELD_command: return pp->getCommand();
        case FIELD_param1: return pp->getParam1();
        case FIELD_param2: return pp->getParam2();
        case FIELD_batteryVoltage: return pp->getBatteryVoltage();
        case FIELD_batteryRemaining: return pp->getBatteryRemaining();
        case FIELD_creationTime: return pp->getCreationTime().dbl();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MavlinkPacket' as cValue -- field index out of range?", field);
    }
}

void MavlinkPacketDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        case FIELD_magic: pp->setMagic(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_payloadLength: pp->setPayloadLength(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_incompatFlags: pp->setIncompatFlags(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_compatFlags: pp->setCompatFlags(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_sequence: pp->setSequence(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_systemId: pp->setSystemId(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_componentId: pp->setComponentId(omnetpp::checked_int_cast<uint8_t>(value.intValue())); break;
        case FIELD_messageId: pp->setMessageId(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_senderRole: pp->setSenderRole(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_attackPhase: pp->setAttackPhase(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_isSpoofed: pp->setIsSpoofed(value.boolValue()); break;
        case FIELD_isInjected: pp->setIsInjected(value.boolValue()); break;
        case FIELD_isFromHoneyDrone: pp->setIsFromHoneyDrone(value.boolValue()); break;
        case FIELD_attackerLevel: pp->setAttackerLevel(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_mavType: pp->setMavType(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_autopilotType: pp->setAutopilotType(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_baseMode: pp->setBaseMode(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_systemStatus: pp->setSystemStatus(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_fixType: pp->setFixType(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_latitude: pp->setLatitude(value.doubleValue()); break;
        case FIELD_longitude: pp->setLongitude(value.doubleValue()); break;
        case FIELD_altitude: pp->setAltitude(value.doubleValue()); break;
        case FIELD_groundspeed: pp->setGroundspeed(value.doubleValue()); break;
        case FIELD_satellitesVisible: pp->setSatellitesVisible(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_roll: pp->setRoll(value.doubleValue()); break;
        case FIELD_pitch: pp->setPitch(value.doubleValue()); break;
        case FIELD_yaw: pp->setYaw(value.doubleValue()); break;
        case FIELD_targetSystem: pp->setTargetSystem(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_targetComponent: pp->setTargetComponent(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_command: pp->setCommand(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_param1: pp->setParam1(value.doubleValue()); break;
        case FIELD_param2: pp->setParam2(value.doubleValue()); break;
        case FIELD_batteryVoltage: pp->setBatteryVoltage(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_batteryRemaining: pp->setBatteryRemaining(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_creationTime: pp->setCreationTime(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MavlinkPacket'", field);
    }
}

const char *MavlinkPacketDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MavlinkPacketDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MavlinkPacketDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MavlinkPacket *pp = omnetpp::fromAnyPtr<MavlinkPacket>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MavlinkPacket'", field);
    }
}

Register_Class(CtiAlert)

CtiAlert::CtiAlert() : ::inet::FieldsChunk()
{
}

CtiAlert::CtiAlert(const CtiAlert& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

CtiAlert::~CtiAlert()
{
}

CtiAlert& CtiAlert::operator=(const CtiAlert& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void CtiAlert::copy(const CtiAlert& other)
{
    this->classification = other.classification;
    this->confidence = other.confidence;
    this->mitreTactic = other.mitreTactic;
    this->threatScore = other.threatScore;
    this->isWifiDeauth_ = other.isWifiDeauth_;
    this->isMavlinkInjection_ = other.isMavlinkInjection_;
    this->isGpsSpoofing_ = other.isGpsSpoofing_;
    this->isDos_ = other.isDos_;
}

void CtiAlert::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->classification);
    doParsimPacking(b,this->confidence);
    doParsimPacking(b,this->mitreTactic);
    doParsimPacking(b,this->threatScore);
    doParsimPacking(b,this->isWifiDeauth_);
    doParsimPacking(b,this->isMavlinkInjection_);
    doParsimPacking(b,this->isGpsSpoofing_);
    doParsimPacking(b,this->isDos_);
}

void CtiAlert::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->classification);
    doParsimUnpacking(b,this->confidence);
    doParsimUnpacking(b,this->mitreTactic);
    doParsimUnpacking(b,this->threatScore);
    doParsimUnpacking(b,this->isWifiDeauth_);
    doParsimUnpacking(b,this->isMavlinkInjection_);
    doParsimUnpacking(b,this->isGpsSpoofing_);
    doParsimUnpacking(b,this->isDos_);
}

int CtiAlert::getClassification() const
{
    return this->classification;
}

void CtiAlert::setClassification(int classification)
{
    handleChange();
    this->classification = classification;
}

double CtiAlert::getConfidence() const
{
    return this->confidence;
}

void CtiAlert::setConfidence(double confidence)
{
    handleChange();
    this->confidence = confidence;
}

const char * CtiAlert::getMitreTactic() const
{
    return this->mitreTactic.c_str();
}

void CtiAlert::setMitreTactic(const char * mitreTactic)
{
    handleChange();
    this->mitreTactic = mitreTactic;
}

double CtiAlert::getThreatScore() const
{
    return this->threatScore;
}

void CtiAlert::setThreatScore(double threatScore)
{
    handleChange();
    this->threatScore = threatScore;
}

bool CtiAlert::isWifiDeauth() const
{
    return this->isWifiDeauth_;
}

void CtiAlert::setIsWifiDeauth(bool isWifiDeauth)
{
    handleChange();
    this->isWifiDeauth_ = isWifiDeauth;
}

bool CtiAlert::isMavlinkInjection() const
{
    return this->isMavlinkInjection_;
}

void CtiAlert::setIsMavlinkInjection(bool isMavlinkInjection)
{
    handleChange();
    this->isMavlinkInjection_ = isMavlinkInjection;
}

bool CtiAlert::isGpsSpoofing() const
{
    return this->isGpsSpoofing_;
}

void CtiAlert::setIsGpsSpoofing(bool isGpsSpoofing)
{
    handleChange();
    this->isGpsSpoofing_ = isGpsSpoofing;
}

bool CtiAlert::isDos() const
{
    return this->isDos_;
}

void CtiAlert::setIsDos(bool isDos)
{
    handleChange();
    this->isDos_ = isDos;
}

class CtiAlertDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_classification,
        FIELD_confidence,
        FIELD_mitreTactic,
        FIELD_threatScore,
        FIELD_isWifiDeauth,
        FIELD_isMavlinkInjection,
        FIELD_isGpsSpoofing,
        FIELD_isDos,
    };
  public:
    CtiAlertDescriptor();
    virtual ~CtiAlertDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(CtiAlertDescriptor)

CtiAlertDescriptor::CtiAlertDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(CtiAlert)), "inet::FieldsChunk")
{
    propertyNames = nullptr;
}

CtiAlertDescriptor::~CtiAlertDescriptor()
{
    delete[] propertyNames;
}

bool CtiAlertDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<CtiAlert *>(obj)!=nullptr;
}

const char **CtiAlertDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *CtiAlertDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int CtiAlertDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 8+base->getFieldCount() : 8;
}

unsigned int CtiAlertDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_classification
        FD_ISEDITABLE,    // FIELD_confidence
        FD_ISEDITABLE,    // FIELD_mitreTactic
        FD_ISEDITABLE,    // FIELD_threatScore
        FD_ISEDITABLE,    // FIELD_isWifiDeauth
        FD_ISEDITABLE,    // FIELD_isMavlinkInjection
        FD_ISEDITABLE,    // FIELD_isGpsSpoofing
        FD_ISEDITABLE,    // FIELD_isDos
    };
    return (field >= 0 && field < 8) ? fieldTypeFlags[field] : 0;
}

const char *CtiAlertDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "classification",
        "confidence",
        "mitreTactic",
        "threatScore",
        "isWifiDeauth",
        "isMavlinkInjection",
        "isGpsSpoofing",
        "isDos",
    };
    return (field >= 0 && field < 8) ? fieldNames[field] : nullptr;
}

int CtiAlertDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "classification") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "confidence") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "mitreTactic") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "threatScore") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "isWifiDeauth") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "isMavlinkInjection") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "isGpsSpoofing") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "isDos") == 0) return baseIndex + 7;
    return base ? base->findField(fieldName) : -1;
}

const char *CtiAlertDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "int",    // FIELD_classification
        "double",    // FIELD_confidence
        "string",    // FIELD_mitreTactic
        "double",    // FIELD_threatScore
        "bool",    // FIELD_isWifiDeauth
        "bool",    // FIELD_isMavlinkInjection
        "bool",    // FIELD_isGpsSpoofing
        "bool",    // FIELD_isDos
    };
    return (field >= 0 && field < 8) ? fieldTypeStrings[field] : nullptr;
}

const char **CtiAlertDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *CtiAlertDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int CtiAlertDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void CtiAlertDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'CtiAlert'", field);
    }
}

const char *CtiAlertDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string CtiAlertDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        case FIELD_classification: return long2string(pp->getClassification());
        case FIELD_confidence: return double2string(pp->getConfidence());
        case FIELD_mitreTactic: return oppstring2string(pp->getMitreTactic());
        case FIELD_threatScore: return double2string(pp->getThreatScore());
        case FIELD_isWifiDeauth: return bool2string(pp->isWifiDeauth());
        case FIELD_isMavlinkInjection: return bool2string(pp->isMavlinkInjection());
        case FIELD_isGpsSpoofing: return bool2string(pp->isGpsSpoofing());
        case FIELD_isDos: return bool2string(pp->isDos());
        default: return "";
    }
}

void CtiAlertDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        case FIELD_classification: pp->setClassification(string2long(value)); break;
        case FIELD_confidence: pp->setConfidence(string2double(value)); break;
        case FIELD_mitreTactic: pp->setMitreTactic((value)); break;
        case FIELD_threatScore: pp->setThreatScore(string2double(value)); break;
        case FIELD_isWifiDeauth: pp->setIsWifiDeauth(string2bool(value)); break;
        case FIELD_isMavlinkInjection: pp->setIsMavlinkInjection(string2bool(value)); break;
        case FIELD_isGpsSpoofing: pp->setIsGpsSpoofing(string2bool(value)); break;
        case FIELD_isDos: pp->setIsDos(string2bool(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'CtiAlert'", field);
    }
}

omnetpp::cValue CtiAlertDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        case FIELD_classification: return pp->getClassification();
        case FIELD_confidence: return pp->getConfidence();
        case FIELD_mitreTactic: return pp->getMitreTactic();
        case FIELD_threatScore: return pp->getThreatScore();
        case FIELD_isWifiDeauth: return pp->isWifiDeauth();
        case FIELD_isMavlinkInjection: return pp->isMavlinkInjection();
        case FIELD_isGpsSpoofing: return pp->isGpsSpoofing();
        case FIELD_isDos: return pp->isDos();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'CtiAlert' as cValue -- field index out of range?", field);
    }
}

void CtiAlertDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        case FIELD_classification: pp->setClassification(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_confidence: pp->setConfidence(value.doubleValue()); break;
        case FIELD_mitreTactic: pp->setMitreTactic(value.stringValue()); break;
        case FIELD_threatScore: pp->setThreatScore(value.doubleValue()); break;
        case FIELD_isWifiDeauth: pp->setIsWifiDeauth(value.boolValue()); break;
        case FIELD_isMavlinkInjection: pp->setIsMavlinkInjection(value.boolValue()); break;
        case FIELD_isGpsSpoofing: pp->setIsGpsSpoofing(value.boolValue()); break;
        case FIELD_isDos: pp->setIsDos(value.boolValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'CtiAlert'", field);
    }
}

const char *CtiAlertDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr CtiAlertDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void CtiAlertDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    CtiAlert *pp = omnetpp::fromAnyPtr<CtiAlert>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'CtiAlert'", field);
    }
}

Register_Class(MtdAction)

MtdAction::MtdAction() : ::inet::FieldsChunk()
{
}

MtdAction::MtdAction(const MtdAction& other) : ::inet::FieldsChunk(other)
{
    copy(other);
}

MtdAction::~MtdAction()
{
}

MtdAction& MtdAction::operator=(const MtdAction& other)
{
    if (this == &other) return *this;
    ::inet::FieldsChunk::operator=(other);
    copy(other);
    return *this;
}

void MtdAction::copy(const MtdAction& other)
{
    this->shuffleIntensity = other.shuffleIntensity;
    this->portHopIntensity = other.portHopIntensity;
    this->decoyIntensity = other.decoyIntensity;
    this->blacklistIntensity = other.blacklistIntensity;
    this->swapIntensity = other.swapIntensity;
    this->blacklistDuration = other.blacklistDuration;
    this->swapTarget = other.swapTarget;
    this->defenseProbability = other.defenseProbability;
    this->cdi = other.cdi;
    this->redundancy = other.redundancy;
    this->totalCost = other.totalCost;
    this->attackerLevel = other.attackerLevel;
}

void MtdAction::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::inet::FieldsChunk::parsimPack(b);
    doParsimPacking(b,this->shuffleIntensity);
    doParsimPacking(b,this->portHopIntensity);
    doParsimPacking(b,this->decoyIntensity);
    doParsimPacking(b,this->blacklistIntensity);
    doParsimPacking(b,this->swapIntensity);
    doParsimPacking(b,this->blacklistDuration);
    doParsimPacking(b,this->swapTarget);
    doParsimPacking(b,this->defenseProbability);
    doParsimPacking(b,this->cdi);
    doParsimPacking(b,this->redundancy);
    doParsimPacking(b,this->totalCost);
    doParsimPacking(b,this->attackerLevel);
}

void MtdAction::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::inet::FieldsChunk::parsimUnpack(b);
    doParsimUnpacking(b,this->shuffleIntensity);
    doParsimUnpacking(b,this->portHopIntensity);
    doParsimUnpacking(b,this->decoyIntensity);
    doParsimUnpacking(b,this->blacklistIntensity);
    doParsimUnpacking(b,this->swapIntensity);
    doParsimUnpacking(b,this->blacklistDuration);
    doParsimUnpacking(b,this->swapTarget);
    doParsimUnpacking(b,this->defenseProbability);
    doParsimUnpacking(b,this->cdi);
    doParsimUnpacking(b,this->redundancy);
    doParsimUnpacking(b,this->totalCost);
    doParsimUnpacking(b,this->attackerLevel);
}

double MtdAction::getShuffleIntensity() const
{
    return this->shuffleIntensity;
}

void MtdAction::setShuffleIntensity(double shuffleIntensity)
{
    handleChange();
    this->shuffleIntensity = shuffleIntensity;
}

double MtdAction::getPortHopIntensity() const
{
    return this->portHopIntensity;
}

void MtdAction::setPortHopIntensity(double portHopIntensity)
{
    handleChange();
    this->portHopIntensity = portHopIntensity;
}

double MtdAction::getDecoyIntensity() const
{
    return this->decoyIntensity;
}

void MtdAction::setDecoyIntensity(double decoyIntensity)
{
    handleChange();
    this->decoyIntensity = decoyIntensity;
}

double MtdAction::getBlacklistIntensity() const
{
    return this->blacklistIntensity;
}

void MtdAction::setBlacklistIntensity(double blacklistIntensity)
{
    handleChange();
    this->blacklistIntensity = blacklistIntensity;
}

double MtdAction::getSwapIntensity() const
{
    return this->swapIntensity;
}

void MtdAction::setSwapIntensity(double swapIntensity)
{
    handleChange();
    this->swapIntensity = swapIntensity;
}

double MtdAction::getBlacklistDuration() const
{
    return this->blacklistDuration;
}

void MtdAction::setBlacklistDuration(double blacklistDuration)
{
    handleChange();
    this->blacklistDuration = blacklistDuration;
}

double MtdAction::getSwapTarget() const
{
    return this->swapTarget;
}

void MtdAction::setSwapTarget(double swapTarget)
{
    handleChange();
    this->swapTarget = swapTarget;
}

double MtdAction::getDefenseProbability() const
{
    return this->defenseProbability;
}

void MtdAction::setDefenseProbability(double defenseProbability)
{
    handleChange();
    this->defenseProbability = defenseProbability;
}

double MtdAction::getCdi() const
{
    return this->cdi;
}

void MtdAction::setCdi(double cdi)
{
    handleChange();
    this->cdi = cdi;
}

double MtdAction::getRedundancy() const
{
    return this->redundancy;
}

void MtdAction::setRedundancy(double redundancy)
{
    handleChange();
    this->redundancy = redundancy;
}

double MtdAction::getTotalCost() const
{
    return this->totalCost;
}

void MtdAction::setTotalCost(double totalCost)
{
    handleChange();
    this->totalCost = totalCost;
}

int MtdAction::getAttackerLevel() const
{
    return this->attackerLevel;
}

void MtdAction::setAttackerLevel(int attackerLevel)
{
    handleChange();
    this->attackerLevel = attackerLevel;
}

class MtdActionDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_shuffleIntensity,
        FIELD_portHopIntensity,
        FIELD_decoyIntensity,
        FIELD_blacklistIntensity,
        FIELD_swapIntensity,
        FIELD_blacklistDuration,
        FIELD_swapTarget,
        FIELD_defenseProbability,
        FIELD_cdi,
        FIELD_redundancy,
        FIELD_totalCost,
        FIELD_attackerLevel,
    };
  public:
    MtdActionDescriptor();
    virtual ~MtdActionDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(MtdActionDescriptor)

MtdActionDescriptor::MtdActionDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(MtdAction)), "inet::FieldsChunk")
{
    propertyNames = nullptr;
}

MtdActionDescriptor::~MtdActionDescriptor()
{
    delete[] propertyNames;
}

bool MtdActionDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<MtdAction *>(obj)!=nullptr;
}

const char **MtdActionDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *MtdActionDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

int MtdActionDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 12+base->getFieldCount() : 12;
}

unsigned int MtdActionDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_shuffleIntensity
        FD_ISEDITABLE,    // FIELD_portHopIntensity
        FD_ISEDITABLE,    // FIELD_decoyIntensity
        FD_ISEDITABLE,    // FIELD_blacklistIntensity
        FD_ISEDITABLE,    // FIELD_swapIntensity
        FD_ISEDITABLE,    // FIELD_blacklistDuration
        FD_ISEDITABLE,    // FIELD_swapTarget
        FD_ISEDITABLE,    // FIELD_defenseProbability
        FD_ISEDITABLE,    // FIELD_cdi
        FD_ISEDITABLE,    // FIELD_redundancy
        FD_ISEDITABLE,    // FIELD_totalCost
        FD_ISEDITABLE,    // FIELD_attackerLevel
    };
    return (field >= 0 && field < 12) ? fieldTypeFlags[field] : 0;
}

const char *MtdActionDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "shuffleIntensity",
        "portHopIntensity",
        "decoyIntensity",
        "blacklistIntensity",
        "swapIntensity",
        "blacklistDuration",
        "swapTarget",
        "defenseProbability",
        "cdi",
        "redundancy",
        "totalCost",
        "attackerLevel",
    };
    return (field >= 0 && field < 12) ? fieldNames[field] : nullptr;
}

int MtdActionDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "shuffleIntensity") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "portHopIntensity") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "decoyIntensity") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "blacklistIntensity") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "swapIntensity") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "blacklistDuration") == 0) return baseIndex + 5;
    if (strcmp(fieldName, "swapTarget") == 0) return baseIndex + 6;
    if (strcmp(fieldName, "defenseProbability") == 0) return baseIndex + 7;
    if (strcmp(fieldName, "cdi") == 0) return baseIndex + 8;
    if (strcmp(fieldName, "redundancy") == 0) return baseIndex + 9;
    if (strcmp(fieldName, "totalCost") == 0) return baseIndex + 10;
    if (strcmp(fieldName, "attackerLevel") == 0) return baseIndex + 11;
    return base ? base->findField(fieldName) : -1;
}

const char *MtdActionDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "double",    // FIELD_shuffleIntensity
        "double",    // FIELD_portHopIntensity
        "double",    // FIELD_decoyIntensity
        "double",    // FIELD_blacklistIntensity
        "double",    // FIELD_swapIntensity
        "double",    // FIELD_blacklistDuration
        "double",    // FIELD_swapTarget
        "double",    // FIELD_defenseProbability
        "double",    // FIELD_cdi
        "double",    // FIELD_redundancy
        "double",    // FIELD_totalCost
        "int",    // FIELD_attackerLevel
    };
    return (field >= 0 && field < 12) ? fieldTypeStrings[field] : nullptr;
}

const char **MtdActionDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *MtdActionDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int MtdActionDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void MtdActionDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'MtdAction'", field);
    }
}

const char *MtdActionDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string MtdActionDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        case FIELD_shuffleIntensity: return double2string(pp->getShuffleIntensity());
        case FIELD_portHopIntensity: return double2string(pp->getPortHopIntensity());
        case FIELD_decoyIntensity: return double2string(pp->getDecoyIntensity());
        case FIELD_blacklistIntensity: return double2string(pp->getBlacklistIntensity());
        case FIELD_swapIntensity: return double2string(pp->getSwapIntensity());
        case FIELD_blacklistDuration: return double2string(pp->getBlacklistDuration());
        case FIELD_swapTarget: return double2string(pp->getSwapTarget());
        case FIELD_defenseProbability: return double2string(pp->getDefenseProbability());
        case FIELD_cdi: return double2string(pp->getCdi());
        case FIELD_redundancy: return double2string(pp->getRedundancy());
        case FIELD_totalCost: return double2string(pp->getTotalCost());
        case FIELD_attackerLevel: return long2string(pp->getAttackerLevel());
        default: return "";
    }
}

void MtdActionDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        case FIELD_shuffleIntensity: pp->setShuffleIntensity(string2double(value)); break;
        case FIELD_portHopIntensity: pp->setPortHopIntensity(string2double(value)); break;
        case FIELD_decoyIntensity: pp->setDecoyIntensity(string2double(value)); break;
        case FIELD_blacklistIntensity: pp->setBlacklistIntensity(string2double(value)); break;
        case FIELD_swapIntensity: pp->setSwapIntensity(string2double(value)); break;
        case FIELD_blacklistDuration: pp->setBlacklistDuration(string2double(value)); break;
        case FIELD_swapTarget: pp->setSwapTarget(string2double(value)); break;
        case FIELD_defenseProbability: pp->setDefenseProbability(string2double(value)); break;
        case FIELD_cdi: pp->setCdi(string2double(value)); break;
        case FIELD_redundancy: pp->setRedundancy(string2double(value)); break;
        case FIELD_totalCost: pp->setTotalCost(string2double(value)); break;
        case FIELD_attackerLevel: pp->setAttackerLevel(string2long(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MtdAction'", field);
    }
}

omnetpp::cValue MtdActionDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        case FIELD_shuffleIntensity: return pp->getShuffleIntensity();
        case FIELD_portHopIntensity: return pp->getPortHopIntensity();
        case FIELD_decoyIntensity: return pp->getDecoyIntensity();
        case FIELD_blacklistIntensity: return pp->getBlacklistIntensity();
        case FIELD_swapIntensity: return pp->getSwapIntensity();
        case FIELD_blacklistDuration: return pp->getBlacklistDuration();
        case FIELD_swapTarget: return pp->getSwapTarget();
        case FIELD_defenseProbability: return pp->getDefenseProbability();
        case FIELD_cdi: return pp->getCdi();
        case FIELD_redundancy: return pp->getRedundancy();
        case FIELD_totalCost: return pp->getTotalCost();
        case FIELD_attackerLevel: return pp->getAttackerLevel();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'MtdAction' as cValue -- field index out of range?", field);
    }
}

void MtdActionDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        case FIELD_shuffleIntensity: pp->setShuffleIntensity(value.doubleValue()); break;
        case FIELD_portHopIntensity: pp->setPortHopIntensity(value.doubleValue()); break;
        case FIELD_decoyIntensity: pp->setDecoyIntensity(value.doubleValue()); break;
        case FIELD_blacklistIntensity: pp->setBlacklistIntensity(value.doubleValue()); break;
        case FIELD_swapIntensity: pp->setSwapIntensity(value.doubleValue()); break;
        case FIELD_blacklistDuration: pp->setBlacklistDuration(value.doubleValue()); break;
        case FIELD_swapTarget: pp->setSwapTarget(value.doubleValue()); break;
        case FIELD_defenseProbability: pp->setDefenseProbability(value.doubleValue()); break;
        case FIELD_cdi: pp->setCdi(value.doubleValue()); break;
        case FIELD_redundancy: pp->setRedundancy(value.doubleValue()); break;
        case FIELD_totalCost: pp->setTotalCost(value.doubleValue()); break;
        case FIELD_attackerLevel: pp->setAttackerLevel(omnetpp::checked_int_cast<int>(value.intValue())); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MtdAction'", field);
    }
}

const char *MtdActionDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr MtdActionDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void MtdActionDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    MtdAction *pp = omnetpp::fromAnyPtr<MtdAction>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'MtdAction'", field);
    }
}

namespace omnetpp {

}  // namespace omnetpp

