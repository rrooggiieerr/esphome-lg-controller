import esphome.codegen as cg
from esphome.components import climate
import esphome.config_validation as cv

from .. import CONF_LG_CONTROLLER_ID, LGControllerComponent

DEPENDENCIES = ["lg_controller"]
CODEOWNERS = ["@JanM321", "@rrooggiieerr"]

# Limits for the frontend range (`visual:` in the climate config). Below MIN_TEMP_SETPOINT the
# temperature offset is used, and above MAX_TEMP_SETPOINT the unit can't cope with a positive offset.
VISUAL_MIN_TEMPERATURE_LIMIT = 10.0
VISUAL_MAX_TEMPERATURE_LIMIT = 30.0


def validate_visual_temperatures(config):
    visual = config.get("visual", {})
    min_temperature = visual.get("min_temperature")
    if min_temperature is not None and min_temperature < VISUAL_MIN_TEMPERATURE_LIMIT:
        raise cv.Invalid(
            f"visual min_temperature must be at least {VISUAL_MIN_TEMPERATURE_LIMIT}"
        )
    max_temperature = visual.get("max_temperature")
    if max_temperature is not None and max_temperature > VISUAL_MAX_TEMPERATURE_LIMIT:
        raise cv.Invalid(
            f"visual max_temperature must be at most {VISUAL_MAX_TEMPERATURE_LIMIT}"
        )
    return config


CONFIG_SCHEMA = cv.All(
    # Declare the entity as a plain Climate. climate_schema declares an ID of the class it is given,
    # and an extra LGControllerComponent ID would make the lg_controller_id lookup ambiguous.
    climate.climate_schema(climate.Climate)
    .extend(
        {
            cv.GenerateID(CONF_LG_CONTROLLER_ID): cv.use_id(LGControllerComponent),
        }
    )
    .extend(cv.COMPONENT_SCHEMA),
    validate_visual_temperatures,
)


async def to_code(config):
    # The climate entity is the LG Controller component itself, configured by `lg_controller:`.
    var = await cg.get_variable(config[CONF_LG_CONTROLLER_ID])
    await climate.register_climate(var, config)
