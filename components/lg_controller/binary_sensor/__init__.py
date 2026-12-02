import esphome.codegen as cg
from esphome.components import binary_sensor, lg_controller
import esphome.config_validation as cv
from esphome.const import CONF_ID

from .. import ENTITY_ID, LG_DEVICE_SCHEMA, lg_controller_ns

DEPENDENCIES = ["lg_controller"]
CODEOWNERS = ["@JanM321", "@rrooggiieerr"]

# Can we get these from lg_controller.h?
LG_ENTITY_PREHEAT = "preheat"
LG_ENTITY_OUTDOOR = "outdoor"
LG_ENTITY_AUTO_DRY_ACTIVE = "auto_dry_active"
LG_ENTITY_FILTER = "filter"
LG_ENTITY_OIL_CHANGE = "oil_change"
LG_ENTITY_ROBOT_CLEAN_ACTIVE = "robot_clean_active"

LG_ENTITY_ICONS = {
    LG_ENTITY_PREHEAT: "mdi:heat-wave",
    LG_ENTITY_OUTDOOR: "mdi:fan",
    LG_ENTITY_AUTO_DRY_ACTIVE: "mdi:fan-clock",
    LG_ENTITY_FILTER: "mdi:air-filter",
    LG_ENTITY_OIL_CHANGE: "mdi:oil",
    LG_ENTITY_ROBOT_CLEAN_ACTIVE: "mdi:broom",
}

LGBinarySensor = lg_controller_ns.class_(
    "LGBinarySensor", binary_sensor.BinarySensor, cg.Component
)

CONFIG_SCHEMA = cv.All(
    binary_sensor.binary_sensor_schema(LGBinarySensor)
    .extend(LG_DEVICE_SCHEMA)
    .extend(
        {
            cv.GenerateID(CONF_ID): cv.declare_id(LGBinarySensor),
            cv.Required(ENTITY_ID): cv.one_of(
                LG_ENTITY_PREHEAT,
                LG_ENTITY_OUTDOOR,
                LG_ENTITY_AUTO_DRY_ACTIVE,
                LG_ENTITY_FILTER,
                LG_ENTITY_OIL_CHANGE,
                LG_ENTITY_ROBOT_CLEAN_ACTIVE,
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
    await binary_sensor.register_binary_sensor(var, config)
    await lg_controller.register_lg_device(var, config)
