#pragma once

#include "esphome/components/binary_sensor/binary_sensor.h"
#include "esphome/components/climate/climate.h"
#include "esphome/components/number/number.h"
#include "esphome/components/select/select.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/switch/switch.h"
#include "esphome/components/uart/uart.h"

#include <map>

namespace esphome {
namespace lg_controller {

static constexpr size_t MIN_TEMP_SETPOINT = 16;
static constexpr size_t MAX_TEMP_SETPOINT = 30;

// Fan speeds without a built-in ESPHome fan mode, offered as custom fan modes.
static constexpr const char *FAN_MODE_LOW_MEDIUM = "Low-Medium";
static constexpr const char *FAN_MODE_MEDIUM_HIGH = "Medium-High";
static constexpr const char *FAN_MODE_POWER = "Power";

#define LG_ENTITY_PREHEAT "preheat"
#define LG_ENTITY_OUTDOOR "outdoor"
#define LG_ENTITY_AUTO_DRY_ACTIVE "auto_dry_active"
#define LG_ENTITY_FILTER "filter"
#define LG_ENTITY_OIL_CHANGE "oil_change"
#define LG_ENTITY_ROBOT_CLEAN_ACTIVE "robot_clean_active"
#define LG_ENTITY_FAN_SPEED_SLOW "fan_speed_slow"
#define LG_ENTITY_FAN_SPEED_LOW "fan_speed_low"
#define LG_ENTITY_FAN_SPEED_MEDIUM "fan_speed_medium"
#define LG_ENTITY_FAN_SPEED_HIGH "fan_speed_high"
#define LG_ENTITY_SLEEP_TIMER "sleep_timer"
#define LG_ENTITY_VANE_POSITION_1 "vane_position_1"
#define LG_ENTITY_VANE_POSITION_2 "vane_position_2"
#define LG_ENTITY_VANE_POSITION_3 "vane_position_3"
#define LG_ENTITY_VANE_POSITION_4 "vane_position_4"
#define LG_ENTITY_OVERHEATING "overheating"
#define LG_ENTITY_OVERCOOLING "overcooling"
#define LG_ENTITY_ERROR_CODE "error_code"
#define LG_ENTITY_PIPE_TEMPERATURE_IN "pipe_temperature_in"
#define LG_ENTITY_PIPE_TEMPERATURE_MID "pipe_temperature_mid"
#define LG_ENTITY_PIPE_TEMPERATURE_OUT "pipe_temperature_out"
#define LG_ENTITY_AIR_PURIFIER "air_purifier"
#define LG_ENTITY_INTERNAL_THERMISTOR "internal_thermistor"
#define LG_ENTITY_AUTO_DRY "auto_dry"
#define LG_ENTITY_AUTO_OFF "auto_off"

class LGEntity;

enum class LgCapability {
  SWIRL,
  HORIZONTAL_SWING,
  VERTICAL_SWING,

  PURIFIER,
  HUMIDIFIER,
  MODE_AUTO,
  MODE_AI,
  MODE_HEATING,
  MODE_FAN,
  MODE_DEHUMIDIFY,

  FAN_AUTO,
  FAN_POWER,
  FAN_HIGH,
  FAN_MEDIUM,
  FAN_LOW,
  FAN_SLOW,

  HAS_VERTICAL_VANE,
  HAS_ESP_VALUE_SETTING,
  HAS_STATIC_PRESSURE_SETTING,
  HAS_CEILING_HEIGHT_SETTING,
  ROBOT_CLEAN,
  AUTO_DRY,

  HALF_DEGREES,
  HAS_ONE_VANE,
  HAS_TWO_VANES,
  HAS_FOUR_VANES,

  FAN_LOW_MEDIUM,
  FAN_MEDIUM_HIGH,
  MINIMUM_COOLING_TARGET_16,

  OVERHEATING_SETTING,

  OVERCOOLING_SETTING,
  ENERGY_USAGE_SETTING,

  AUTO_START_SETTING,

  ENERGY_SAVING,
};

class LGControllerComponent : public esphome::Component, public climate::Climate, public uart::UARTDevice {
 public:
  LGControllerComponent(InternalGPIOPin *rx_pin) : rx_pin_(*rx_pin) {}
  void setup() override;
  void dump_config() override;
  void set_temperature_sensor(sensor::Sensor *temperature_sensor) { this->temperature_sensor_ = temperature_sensor; }
  void set_slave(bool slave) { this->slave_ = slave; }
  void set_fahrenheit(bool fahrenheit) { this->fahrenheit_ = fahrenheit; }
  float get_setup_priority() const override { return esphome::setup_priority::BUS; }
  void control(const climate::ClimateCall &call) override;
  climate::ClimateTraits traits() override { return this->supported_traits_; }
  void set_changed() { this->pending_status_change_ = true; }
  // Sets position of vane index (1-4) to position (0-6).
  void set_vane_position(int index, int position);
  // Sets installer setting fan speed index (0-3 for slow-high) to value (0-255), with "0" being the factory default
  void set_fan_speed(int index, int value);
  void set_overheating(int value);
  void set_overcooling(int value);
  void set_sleep_timer(int minutes);

  void set_purifier(bool value) { this->purifier_ = value; }
  void set_internal_thermistor(bool value) { this->internal_thermistor_ = value; }
  void set_auto_dry(bool value) { this->auto_dry_ = value; }
  // Enables switching the unit off internally once it has reached its target (see start_auto_off_).
  void set_auto_off(bool value);

  void add_entity(std::string entity_id, binary_sensor::BinarySensor *entity);
  void add_entity(std::string entity_id, number::Number *entity);
  void add_entity(std::string entity_id, select::Select *entity);
  void add_entity(std::string entity_id, sensor::Sensor *entity);
  void add_entity(std::string entity_id, switch_::Switch *entity);

 protected:
  static constexpr size_t MsgLen = 13;

  climate::ClimateTraits supported_traits_;

  InternalGPIOPin &rx_pin_;
  sensor::Sensor *temperature_sensor_{nullptr};
  int8_t temperature_offset_ = 0;

  select::Select *vane_select_1_{nullptr};
  select::Select *vane_select_2_{nullptr};
  select::Select *vane_select_3_{nullptr};
  select::Select *vane_select_4_{nullptr};
  select::Select *overheating_select_{nullptr};
  select::Select *overcooling_select_{nullptr};

  number::Number *fan_speed_slow_{nullptr};
  number::Number *fan_speed_low_{nullptr};
  number::Number *fan_speed_medium_{nullptr};
  number::Number *fan_speed_high_{nullptr};

  number::Number *sleep_timer_{nullptr};

  sensor::Sensor *error_code_{nullptr};
  sensor::Sensor *pipe_temp_in_{nullptr};
  sensor::Sensor *pipe_temp_mid_{nullptr};
  sensor::Sensor *pipe_temp_out_{nullptr};
  // Defrost is reported through the climate action (CLIMATE_ACTION_DEFROSTING).
  bool defrost_ = false;
  bool preheat_ = false;
  binary_sensor::BinarySensor *preheat_entity_{nullptr};
  bool outdoor_ = false;
  binary_sensor::BinarySensor *outdoor_entity_{nullptr};
  binary_sensor::BinarySensor *auto_dry_active_entity_{nullptr};
  binary_sensor::BinarySensor *filter_entity_{nullptr};
  binary_sensor::BinarySensor *oil_change_entity_{nullptr};
  binary_sensor::BinarySensor *robot_clean_active_entity_{nullptr};
  uint32_t last_outdoor_change_millis_ = 0;
  // Set by the unit in heating mode (status byte 4, 0x40). Tells heating from cooling in auto mode.
  bool unit_heating_ = false;

  bool purifier_ = false;
  switch_::Switch *purifier_entity_{nullptr};
  bool internal_thermistor_ = true;
  switch_::Switch *internal_thermistor_entity_{nullptr};
  bool auto_dry_ = true;
  switch_::Switch *auto_dry_entity_{nullptr};

  // Auto off: in heat and cool mode, switch the unit off when its compressor stops at the target
  // (so its fan stops too) and back on when the room drifts away from the target. Home Assistant
  // keeps seeing the selected mode while the unit is off.
  static constexpr uint32_t AUTO_OFF_MIN_OFF_MILLIS = 3 * 60 * 1000;  // Matches the unit's restart delay.
  static constexpr uint32_t AUTO_OFF_GRACE_MILLIS = 30 * 1000;        // Ignore stale power state after a change.
  // The unit is on at the target but the compressor hasn't run for this long (e.g. after a reboot or
  // when switched on above the target): long enough for the restart delay and preheat.
  static constexpr uint32_t AUTO_OFF_IDLE_MILLIS = 5 * 60 * 1000;
  switch_::Switch *auto_off_entity_{nullptr};
  bool auto_off_enabled_ = false;
  bool auto_off_active_ = false;          // The unit is switched off by auto off.
  uint32_t auto_off_changed_millis_ = 0;  // When auto off last switched the unit off or on.
  bool auto_off_outdoor_running_ = false;
  bool unit_reported_on_ = false;  // Power state in the unit's last status message.
  uint32_t unit_on_millis_ = 0;    // When the unit last reported being switched on.

  uint8_t recv_buf_[MsgLen] = {};
  uint32_t recv_buf_len_ = 0;
  uint32_t last_recv_millis_ = 0;

  // Last received 0xC8 message.
  uint8_t last_recv_status_[MsgLen] = {};

  // Last received 0xCA message.
  uint8_t last_recv_type_a_settings_[MsgLen] = {};

  // Last received 0xCB message.
  uint8_t last_recv_type_b_settings_[MsgLen] = {};

  uint8_t send_buf_[MsgLen] = {};
  uint32_t last_sent_status_millis_ = 0;
  uint32_t last_sent_recv_type_b_millis_ = 0;

  enum class PendingSendKind : uint8_t { None, Status, TypeA, TypeB };
  PendingSendKind pending_send_ = PendingSendKind::None;

  bool pending_status_change_ = false;
  bool pending_type_a_settings_change_ = false;
  bool pending_type_b_settings_change_ = false;

  bool is_initializing_ = true;

  uint8_t vane_position_[4] = {0, 0, 0, 0};
  uint8_t fan_speed_[4] = {0, 0, 0, 0};
  uint8_t overheating_ = 0;
  uint8_t overcooling_ = 0;

  optional<uint32_t> sleep_timer_target_millis_{};
  bool active_reservation_ = false;
  bool ignore_sleep_timer_callback_ = false;

  uint32_t NVS_STORAGE_VERSION = 2843656U;  // Change version if the NVSStorage struct changes
  struct NVSStorage {
    uint8_t capabilities_message[13] = {};
    int8_t temperature_offset = 0;
    uint8_t missing_pipe_sensors = 0;
  };
  static constexpr uint8_t PIPE_SENSOR_IN = 0x01;
  static constexpr uint8_t PIPE_SENSOR_OUT = 0x02;
  static constexpr uint8_t PIPE_SENSOR_MID = 0x04;
  NVSStorage nvs_storage_;
  ESPPreferenceObject nvs_pref_;

  bool fahrenheit_ = false;

  // Whether a message came from the HVAC unit, a master controller, or a slave controller.
  enum class MessageSender : uint8_t { Unit, Master, Slave };
  // Set if this controller is configured as slave controller.
  bool slave_ = false;

  bool parse_capability(LgCapability capability);
  void configure_capabilities();
  optional<float> get_room_temp();
  optional<uint32_t> get_sleep_timer_minutes();
  static uint8_t calc_checksum(const uint8_t *buffer);
  void set_swing_mode(climate::ClimateSwingMode mode);
  void send_status_message();
  void send_type_a_settings_message();
  void send_type_b_settings_message(bool timed);
  void process_message(const uint8_t *buffer, bool *had_error);
  void process_status_message(MessageSender sender, const uint8_t *buffer, bool *had_error);
  void process_capabilities_message(MessageSender sender, const uint8_t *buffer);
  void process_type_a_settings_message(MessageSender sender, const uint8_t *buffer);
  void process_type_b_settings_message(MessageSender sender, const uint8_t *buffer);
  void update();
  bool check_can_send_();
  climate::ClimateAction compute_action_() const;
  bool update_action_();
  bool auto_off_mode_() const;
  float auto_off_restart_offset_();
  void start_auto_off_(const char *reason);
  void stop_auto_off_(const char *reason);
  void update_auto_off_();
  bool supports_eco_preset_();
  void save_nvs_storage_();
  void publish_pipe_temperature_(sensor::Sensor *sensor, const char *name, uint8_t raw, int8_t value);
};

class LGEntity {
 public:
  void set_lg_controller_parent(LGControllerComponent *parent);
  void set_entity_id(std::string entity_id) { this->entity_id_ = entity_id; }

 protected:
  LGControllerComponent *parent_{nullptr};
  std::string entity_id_;
};

}  // namespace lg_controller
}  // namespace esphome
