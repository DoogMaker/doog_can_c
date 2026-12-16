#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <cstdint>
#include <unordered_map>
#include <string>
#include <array>

inline constexpr int BROADCAST_FRAME_ID {0x080};
inline constexpr int CMD_FRAME_ID_BASE {0x100};
inline constexpr int MIT_FRAME_ID_BASE {0x110};
inline constexpr int FAST_FRAME_ID_BASE {0x200};
inline constexpr int SLOW_FRAME_ID_BASE {0x280};
inline constexpr int FEEDBACK_FAULT_ID_BASE {0x300};
inline constexpr int FEEDBACK_PARAM_ID_BASE {0x400};
inline constexpr int FEEDBACK_INFO_ID_BASE {0x480};
inline constexpr int FEEDBACK_BOOT_DIAG_ID_BASE {0x500};
inline constexpr int FEEDBACK_BOOTLOADER_ID_BASE {0x580};
inline constexpr int FEEDBACK_FRAME_ID_BASE {FAST_FRAME_ID_BASE};
inline constexpr int NODE_ID_MIN {1};
inline constexpr int NODE_ID_MAX {12};
inline constexpr int CAN_DATA_LEN {8};
inline constexpr int CAN_BITRATE_BPS {1000000};
inline constexpr double COMM_TIMEOUT_MS {20.0};
inline constexpr int LIVE_TIMEOUT_MS {15};
inline constexpr int KEEPALIVE_TICK_MS {2};
inline constexpr int KEEPALIVE_INIT_STAGGER_MS {1};
inline constexpr int SCALE_SPEED {10};
inline constexpr int SCALE_POSITION {10000};
inline constexpr int SCALE_FAST_POSITION {1000};
inline constexpr int SCALE_FAST_VELOCITY {100};
inline constexpr int SCALE_FAST_TORQUE {100};
inline constexpr int SCALE_BUS_VOLTAGE {100};
inline constexpr int SCALE_TEMPERATURE {10};
inline constexpr double SPEED_LIMIT_OUTPUT {16.0};
inline constexpr double SOFT_LIMIT_DEFAULT_MIN {-3.14159};
inline constexpr double SOFT_LIMIT_DEFAULT_MAX {3.14159};
inline constexpr double GEAR_RATIO {12.5};
inline constexpr double MIT_Q_LSB {0.00125};
inline constexpr double MIT_V_LSB {0.1};
inline constexpr double MIT_KP_LSB {0.001};
inline constexpr double MIT_KD_LSB {0.0001};
inline constexpr double MIT_TAU_LSB {0.001};
inline constexpr int FIRMWARE_MAJOR_VERSION {1};
inline constexpr int HARDWARE_VERSION {1};
inline constexpr int PROTOCOL_VERSION {1};
inline constexpr int CAPABILITY_ALL {0x0F};

extern const  std::array<uint8_t, 4> BOOTLOADER_MAGIC;

enum class CmdList: uint8_t
{
    SET_MODE            = 0x01,
    SET_SPEED           = 0x02,
    SET_POSITION        = 0x03,
    SET_ESTOP           = 0x04,
    SET_NODE_ID         = 0x05,
    CLEAR_FAULT         = 0x06,
    GET_STATUS          = 0x07,
    SET_PARAM           = 0x08,
    GET_INFO            = 0x09,
    GET_BOOT_DIAG       = 0x0A,
    ENTER_BOOTLOADER    = 0x0B,
};

extern std::unordered_map<CmdList, int> CMD_DLC;

enum class Mode: uint8_t
{
    IDLE        = 0,
    SPEED       = 1,
    POSITION    = 2,
    MIT         = 3,
};
enum class SafetyState: uint8_t
{
    READY       = 0,
    DAMPING     = 1,
    FAULT       = 2,
    RECOVERING  = 3,
};
enum class EstoAction: uint8_t
{
    DAMP        = 0,
    COAST       = 1,
    BRAKE       = 2,
};
enum class ParamOpcode: uint8_t
{
    GET_ACTIVE  = 0x00,
    GET_STAGE   = 0x01,
    WRITE       = 0x02,
    COMMIT      = 0x03,
    SAVE        = 0x04,
    READ_ACTIVE     = 0x00,
    READ_STAGED     = 0x01,
    SUBMIT          = 0x03,
    PERSIST         = 0x04,
};
enum class ParamRespOcode: uint8_t
{
    GET_ACTIVE  = 0x80,
    GET_STAGE   = 0x81,
    WRITE       = 0x82,
    COMMIT      = 0x83,
    SAVE        = 0x84,
};
enum class ParamErrorCode: uint8_t
{
    OK          = 0x00,
    ARG         = 0x01,
    UNKNOWN_ID  = 0x02,
    ACCESS      = 0x03,
    TYPE        = 0x04,
    RANGE       = 0x05,
    VALIDATE    = 0x06,
    NOT_INIT    = 0x07,
    NOT_IDLE    = 0x08,
    PENDING     = 0x09,
    FLASH       = 0x0A,
    APPLY       = 0x0B,
    STATE       = 0x0C,
    SUCCESS                 = 0x00,
    INVALID_ARGUMENT        = 0x01,
    UNKNOWN_PARAM_ID        = 0x02,
    READ_ONLY               = 0x03,
    NO_PERMISSION           = 0x03,
    TYPE_UNAVAILABLE        = 0x04,
    VALUE_OUT_OF_RANGE      = 0x05,
    GROUP_CHECK_FAILED      = 0x06,
    PARAM_NOT_INITIALIZED   = 0x07,
    PENDING_UNCOMMITTED     = 0x09,
    FLASH_SAVE_FAILED       = 0x0A,
    APPLY_READBACK_MISMATCH = 0x0B,
};
enum class ParamType: uint8_t
{
    F32 = 0,
    U32 = 1,

};
enum class ParamAccess: uint8_t
{
    READ_WRITE  = 0,
    READ_ONLY   = 1,
};
enum class ParamId: uint16_t
{    
    NONE                    = 0x0000,
    NODE_ID                 = 0x0100,
    POS_ERROR_LIMIT         = 0x0101,
    SOFT_LIMIT_MIN          = 0x0102,
    SOFT_LIMIT_MAX          = 0x0103,
    FF_VEL_GAIN             = 0x0104,
    FF_INERTIA              = 0x0105,
    FF_VISCOSITY            = 0x0106,
    KP_POS                  = 0x0107,
    KI_POS                  = 0x0108,
    KD_POS                  = 0x0109,
    POS_ERR_TIMEOUT_MS      = 0x010A,
    SOFT_LIMIT_TIMEOUT_MS   = 0x010B,
    FOC_SPEED_RAMP_RATE     = 0x010C,
    IA_GAIN                 = 0x010D,
    IB_GAIN                 = 0x010E,
    VBUS_GAIN               = 0x0110,
    NTC_R25_CAL             = 0x0111,
    ENCODER_OFFSET          = 0x0112,
    ENCODER_DIRECTION       = 0x0113,
};
struct ParamSpec
{
    int param_id;
    std::string name;
    ParamType type;
    double minimum;
    double maximum;
    ParamAccess access;
    std::string unit = "";
};

extern std::unordered_map<int, ParamSpec> PARAM_SPECS;

const ParamSpec* param_Spec(int param_id);

enum FaultGroupBitmap: uint16_t
{
    NONE                = 0,           
    SPEED               = 1u << 1,
    ID                  = 1u << 2,
    IQ                  = 1u << 3,
    POS                 = 1u << 4,
    FEEDFORWARD         = 1u << 5,
    VELOCITY_RAMP       = 1u << 6,
    NODE_ID             = 1u << 7,
    ALIGNMENT           = 1u << 8,
    POSITION_FOLLOW     = 1u << 9,
    SOFT_LIMIT          = 1u << 10,
    COMM_LOSS           = 1u << 11,
    ZERO_OFFSET         = 1u << 12,
    CALIBRATION         = 1u << 13,
    VF_ENCODER_FILTER   = 1u << 14,
};
enum class FaultCode: uint8_t
{
    NONE            = 0,
    HARDWARE        = 1,
    STALL           = 2,
    ENCODER_STALL   = 3,
    OVERTEMP        = 4,
    OVERVOLT        = 5,
    UNDERVOLT       = 6,
    OVERSPEED       = 7,
    PHASE_OC        = 8,
    I2T             = 9,
    POS_ERROR       = 10,
    SOFT_LIMIT      = 11,
    COMM_TIMEOUT    = 12,
    TARGET_TIMEOUT  = 13,
};
enum class FaultMask: uint16_t
{
    NONE            = 0,
    HARDWARE        = 1u << static_cast<int>(FaultCode::HARDWARE),
    STALL           = 1u << static_cast<int>(FaultCode::STALL),
    ENCODER_STALL   = 1u << static_cast<int>(FaultCode::ENCODER_STALL),
    OVERTEMP        = 1u << static_cast<int>(FaultCode::OVERTEMP),
    OVERVOLT        = 1u << static_cast<int>(FaultCode::OVERVOLT),
    UNDERVOLT       = 1u << static_cast<int>(FaultCode::UNDERVOLT),
    OVERSPEED       = 1u << static_cast<int>(FaultCode::OVERSPEED),
    PHASE_OC        = 1u << static_cast<int>(FaultCode::PHASE_OC),
    I2T             = 1u << static_cast<int>(FaultCode::I2T),
    POS_ERROR       = 1u << static_cast<int>(FaultCode::POS_ERROR),
    SOFT_LIMIT      = 1u << static_cast<int>(FaultCode::SOFT_LIMIT),
    COMM_TIMEOUT    = 1u << static_cast<int>(FaultCode::COMM_TIMEOUT),
    TARGET_TIMEOUT  = 1u << static_cast<int>(FaultCode::TARGET_TIMEOUT),
};
enum class FaultFlag: uint8_t
{
    NONE                = 0,
    NOT_READY           = 1u << 0,
    DRIVER_STATUS_VALID = 1u << 1,
};
enum class SlowFlag: uint8_t
{
    NONE            = 0,
    RECOVER_READY   = 1u << 0,
    POSITION_VALID  = 1u << 1,
    DERATING        = 1u << 2,
    RESERVED_3      = 1u << 3,
    RESERVED_4      = 1u << 4,
    RESERVED_5      = 1u << 5,
    RESERVED_6      = 1u << 6,
    RESERVED_7      = 1u << 7,
};
inline constexpr int SLOW_FLAG_ACTION_MASK {0x30};
inline constexpr int SLOW_FLAG_ACTION_SHIFT {4};
enum class BootDiagCode: uint8_t
{
    OK                  = 0,
    PARAM_APPLY         = 1,
    TIM1_START          = 2,
    ADC1_CALIBRATION    = 3,
    ADC2_CALIBRATION    = 4,
    SENSE_INIT          = 5,
    UNDERVOLTAGE        = 6,
    DRV_SELF_CHECK      = 7,
};
enum class BootloaderRejectReason: uint8_t
{
    STATE_NOT_ALLOWED   = 1,
    BACKUP_REGISTER     = 2,
};
enum class MotorFaultCode_ff: uint16_t
{
    NONE     = 0,
    VDS_LC   = 1u << 0,
    VDS_HC   = 1u << 1,
    VDS_LB   = 1u << 2,
    VDS_HB   = 1u << 3,
    VDS_LA   = 1u << 4,
    VDS_HA   = 1u << 5,
    OTSD     = 1u << 6,
    UVLO     = 1u << 7,
    GDF      = 1u << 8,
    VDS_OCP  = 1u << 9,
    FAULT    = 1u << 10,
};
enum class MotorFaultCode_ss: uint16_t
{
    NONE     = 0,
    VGS_LC   = 1u << 0,
    VGS_HC   = 1u << 1,
    VGS_LB   = 1u << 2,
    VGS_HB   = 1u << 3,
    VGS_LA   = 1u << 4,
    VGS_HA   = 1u << 5,
    GDUV     = 1u << 6,
    OTW      = 1u << 7,
    SC_OC    = 1u << 8,
    SB_OC    = 1u << 9,
    SA_OC    = 1u << 10,
};

#endif