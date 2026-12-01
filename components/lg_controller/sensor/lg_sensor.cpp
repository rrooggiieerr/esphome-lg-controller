#include "lg_sensor.h"
#include "esphome/core/log.h"

namespace esphome {
namespace lg_controller {

static const char *const TAG = "lg_controller.sensor";

void LGSensor::set_entity_id(std::string entity_id) {
  LGEntity::set_entity_id(entity_id);

  this->parent_->add_entity(entity_id, this);
}

void LGSensor::dump_config() {
  LOG_SENSOR("", "LG Controller sensor", this);
  ESP_LOGCONFIG(TAG, "  Entity: %s", this->entity_id_.c_str());
}

}  // namespace lg_controller
}  // namespace esphome
