#include "lg_binary_sensor.h"
#include "esphome/core/log.h"

namespace esphome {
namespace lg_controller {

static const char *const TAG = "lg_controller.binary_sensor";

void LGBinarySensor::set_entity_id(std::string entity_id) {
  LGEntity::set_entity_id(entity_id);

  this->parent_->add_entity(entity_id, this);
}

void LGBinarySensor::dump_config() {
  LOG_BINARY_SENSOR("", "LG Controller binary sensor", this);
  ESP_LOGCONFIG(TAG, "  Entity: %s", this->entity_id_.c_str());
}

}  // namespace lg_controller
}  // namespace esphome
