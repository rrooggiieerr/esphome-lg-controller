import esphome.codegen as cg
from esphome.components import lg_controller, select
import esphome.config_validation as cv
from esphome.const import CONF_ID

from .. import ENTITY_ID, LG_DEVICE_SCHEMA, lg_controller_ns

DEPENDENCIES = ["lg_controller"]
CODEOWNERS = ["@JanM321", "@rrooggiieerr"]

# Can we get these from lg_controller.h?
LG_ENTITY_VANE_POSITION_1 = "vane_position_1"
LG_ENTITY_VANE_POSITION_2 = "vane_position_2"
LG_ENTITY_VANE_POSITION_3 = "vane_position_3"
LG_ENTITY_VANE_POSITION_4 = "vane_position_4"
LG_ENTITY_OVERHEATING = "overheating"
LG_ENTITY_OVERCOOLING = "overcooling"

LGSelect = lg_controller_ns.class_("LGSelect", select.Select, cg.Component)

CONFIG_SCHEMA = cv.All(
    select.select_schema(LGSelect)
    .extend(LG_DEVICE_SCHEMA)
    .extend(
        {
            cv.GenerateID(CONF_ID): cv.declare_id(LGSelect),
            cv.Required(ENTITY_ID): cv.one_of(
                LG_ENTITY_VANE_POSITION_1,
                LG_ENTITY_VANE_POSITION_2,
                LG_ENTITY_VANE_POSITION_3,
                LG_ENTITY_VANE_POSITION_4,
                LG_ENTITY_OVERHEATING,
                LG_ENTITY_OVERCOOLING,
            ),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)

    options = ["Default", "Up", "2", "3", "4", "5", "Down"]
    if config[ENTITY_ID] == LG_ENTITY_OVERHEATING:
        options = ["Default", "+4°C/+6°C", "+2°C/+4°C", "-1°C/+1°C", "-0.5°C/+0.5°C"]
    elif config[ENTITY_ID] == LG_ENTITY_OVERCOOLING:
        options = ["+0.5°C/-0.5°C", "+6°C/+4°C", "+4°C/+2°C", "+1°C/-1°C"]

    await select.register_select(var, config, options=options)
    await lg_controller.register_lg_device(var, config)
