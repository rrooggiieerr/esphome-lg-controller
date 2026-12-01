#pragma once

#include "esphome/components/sensor/sensor.h"
#include "esphome/components/lg_controller/lg_controller.h"

namespace esphome {
namespace lg_controller {

class LGSensor : public LGEntity, public sensor::Sensor, public Component {
 public:
  void set_entity_id(std::string entity_id);
  void dump_config() override;
};

}  // namespace lg_controller
}  // namespace esphome
