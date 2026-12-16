#include <cstdint>
#include <vector>
#include <unordered_map>
#include <array>
#include <string>
#include "constants.hpp"


const std::array<uint8_t, 4> BOOTLOADER_MAGIC {'F', 'L', 'U', 'P'};

std::unordered_map<CmdList, int> CMD_DLC
{
    {CmdList::SET_MODE, 2},
    {CmdList::SET_SPEED, 3},
    {CmdList::SET_POSITION, 5},
    {CmdList::SET_ESTOP, 2},
    {CmdList::SET_NODE_ID, 2},
    {CmdList::CLEAR_FAULT, 1},
    {CmdList::GET_STATUS, 1},
    {CmdList::GET_INFO, 1},
    {CmdList::GET_BOOT_DIAG, 1},
    {CmdList::ENTER_BOOTLOADER, 5},
};

std::unordered_map<int, ParamSpec> PARAM_SPECS
{
    {static_cast<int>(ParamId::NODE_ID),
        ParamSpec{static_cast<int>(ParamId::NODE_ID), "node_id", ParamType::U32, 1, 12, ParamAccess::READ_ONLY, "1"}},
    {static_cast<int>(ParamId::POS_ERROR_LIMIT),
        ParamSpec{static_cast<int>(ParamId::POS_ERROR_LIMIT), "pos_error_limit", ParamType::F32,0.0001, 6.28319, ParamAccess::READ_WRITE, "rad"}},
    {static_cast<int>(ParamId::SOFT_LIMIT_MIN),
        ParamSpec{static_cast<int>(ParamId::SOFT_LIMIT_MIN), "soft_limit_min", ParamType::F32,-3.141593, 3.141593, ParamAccess::READ_WRITE, "rad"}},
    {static_cast<int>(ParamId::SOFT_LIMIT_MAX),
        ParamSpec{static_cast<int>(ParamId::SOFT_LIMIT_MAX), "soft_limit_max", ParamType::F32,-3.141593, 3.141593, ParamAccess::READ_WRITE, "rad"}},
    {static_cast<int>(ParamId::FF_VEL_GAIN),
        ParamSpec{static_cast<int>(ParamId::FF_VEL_GAIN), "ff_vel_gain", ParamType::F32,0, 2, ParamAccess::READ_WRITE}},
    {static_cast<int>(ParamId::FF_INERTIA),
        ParamSpec{static_cast<int>(ParamId::FF_INERTIA), "ff_inertia", ParamType::F32,0, 100, ParamAccess::READ_WRITE, "kg*m^2"}},
    {static_cast<int>(ParamId::FF_VISCOSITY),
        ParamSpec{static_cast<int>(ParamId::FF_VISCOSITY), "ff_viscosity", ParamType::F32,0, 100, ParamAccess::READ_WRITE, "Nm*s/rad"}},
    {static_cast<int>(ParamId::KP_POS),
        ParamSpec{static_cast<int>(ParamId::KP_POS), "kp_pos", ParamType::F32,0, 1000, ParamAccess::READ_WRITE}},
    {static_cast<int>(ParamId::KI_POS),
        ParamSpec{static_cast<int>(ParamId::KI_POS), "ki_pos", ParamType::F32,0, 10000, ParamAccess::READ_WRITE}},
    {static_cast<int>(ParamId::KD_POS),
        ParamSpec{static_cast<int>(ParamId::KD_POS), "kd_pos", ParamType::F32,0, 1000, ParamAccess::READ_WRITE}},
    {static_cast<int>(ParamId::POS_ERR_TIMEOUT_MS),
        ParamSpec{static_cast<int>(ParamId::POS_ERR_TIMEOUT_MS), "pos_err_timeout_ms", ParamType::U32,1, 60000, ParamAccess::READ_WRITE, "ms"}},
    {static_cast<int>(ParamId::SOFT_LIMIT_TIMEOUT_MS),
        ParamSpec{static_cast<int>(ParamId::SOFT_LIMIT_TIMEOUT_MS), "soft_limit_timeout_ms",ParamType::U32, 1, 60000, ParamAccess::READ_WRITE, "ms"}},
    {static_cast<int>(ParamId::FOC_SPEED_RAMP_RATE),
        ParamSpec{static_cast<int>(ParamId::FOC_SPEED_RAMP_RATE), "foc_speed_ramp_rate", ParamType::F32,0.001, 10000, ParamAccess::READ_WRITE, "rad/s^2"}},
    {static_cast<int>(ParamId::IA_GAIN),
        ParamSpec{static_cast<int>(ParamId::IA_GAIN), "ia_gain", ParamType::F32,0.5, 1.5, ParamAccess::READ_ONLY}},
    {static_cast<int>(ParamId::IB_GAIN),
        ParamSpec{static_cast<int>(ParamId::IB_GAIN), "ib_gain", ParamType::F32,0.5, 1.5, ParamAccess::READ_ONLY}},
    {static_cast<int>(ParamId::VBUS_GAIN),
        ParamSpec{static_cast<int>(ParamId::VBUS_GAIN), "vbus_gain", ParamType::F32,0.5, 1.5, ParamAccess::READ_ONLY}},
    {static_cast<int>(ParamId::NTC_R25_CAL),
        ParamSpec{static_cast<int>(ParamId::NTC_R25_CAL), "ntc_r25_cal", ParamType::F32,1000, 100000, ParamAccess::READ_ONLY, "ohm"}},
    {static_cast<int>(ParamId::ENCODER_OFFSET),
        ParamSpec{static_cast<int>(ParamId::ENCODER_OFFSET), "encoder_offset", ParamType::F32,0, 6.28319, ParamAccess::READ_ONLY, "rad"}},
    {static_cast<int>(ParamId::ENCODER_DIRECTION),
        ParamSpec{static_cast<int>(ParamId::ENCODER_DIRECTION), "encoder_direction", ParamType::F32,-1.0, 1.0, ParamAccess::READ_ONLY}},
};

const ParamSpec* param_Spec(int param_id)
{
    auto it = PARAM_SPECS.find(param_id);
    if(it == PARAM_SPECS.end()) {
        return nullptr;
    }
    else {
        return &it->second;
    }
}

