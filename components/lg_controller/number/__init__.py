import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.const import CONF_ID

from esphome.components import lg_controller, number

from .. import ENTITY_ID, LG_DEVICE_SCHEMA, lg_controller_ns

DEPENDENCIES = ["lg_controller"]
CODEOWNERS = ["@JanM321", "@rrooggiieerr"]

# Can we get these from lg_controller.h?
LG_ENTITY_FAN_SPEED_SLOW = "fan_speed_slow"
LG_ENTITY_FAN_SPEED_LOW = "fan_speed_low"
LG_ENTITY_FAN_SPEED_MEDIUM = "fan_speed_medium"
LG_ENTITY_FAN_SPEED_HIGH = "fan_speed_high"
LG_ENTITY_SLEEP_TIMER = "sleep_timer"

LG_ENTITY_ICONS = {
    LG_ENTITY_FAN_SPEED_SLOW: "mdi:fan-chevron-down",
    LG_ENTITY_FAN_SPEED_LOW: "mdi:fan-speed-1",
    LG_ENTITY_FAN_SPEED_MEDIUM: "mdi:fan-speed-2",
    LG_ENTITY_FAN_SPEED_HIGH: "mdi:fan-speed-3",
    LG_ENTITY_SLEEP_TIMER: "mdi:timer-outline",
}

LGNumber = lg_controller_ns.class_("LGNumber", number.Number, cg.Component)

CONFIG_SCHEMA = cv.All(
    number.number_schema(LGNumber)
    .extend(LG_DEVICE_SCHEMA)
    .extend(
        {
            cv.GenerateID(CONF_ID): cv.declare_id(LGNumber),
            cv.Required(ENTITY_ID): cv.one_of(
                LG_ENTITY_FAN_SPEED_SLOW,
                LG_ENTITY_FAN_SPEED_LOW,
                LG_ENTITY_FAN_SPEED_MEDIUM,
                LG_ENTITY_FAN_SPEED_HIGH,
                LG_ENTITY_SLEEP_TIMER,
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    entity_id = config[ENTITY_ID]
    config["icon"] = LG_ENTITY_ICONS[entity_id]

    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    max_value = 255
    if config[ENTITY_ID] == LG_ENTITY_SLEEP_TIMER:
        max_value = 420
    await number.register_number(var, config, min_value=0, max_value=max_value, step=1)
    await lg_controller.register_lg_device(var, config)
