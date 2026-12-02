import esphome.codegen as cg
from esphome.components import climate, sensor, uart
import esphome.config_validation as cv
from esphome.const import CONF_ID, CONF_RX_PIN, CONF_UART_ID
from esphome.core import CORE
import esphome.final_validate as fv

DEPENDENCIES = ["uart"]
CODEOWNERS = ["@JanM321", "@rrooggiieerr"]
AUTO_LOAD = ["climate"]

TEMPERATURE_SENSOR = "temperature_sensor"
SLAVE = "slave"
FAHRENHEIT = "fahrenheit"

lg_controller_ns = cg.esphome_ns.namespace("lg_controller")
LGControllerComponent = lg_controller_ns.class_(
    "LGControllerComponent", uart.UARTDevice, climate.Climate, cg.Component
)

CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(LGControllerComponent),
            cv.Optional(TEMPERATURE_SENSOR): cv.use_id(sensor.Sensor),
            cv.Optional(SLAVE): cv.boolean,
            cv.Optional(FAHRENHEIT): cv.boolean,
        }
    )
    .extend(uart.UART_DEVICE_SCHEMA)
    .extend(cv.COMPONENT_SCHEMA)
)

BAUD_RATE = 104


def _uart_config(uart_id, full_config):
    for conf in full_config.get("uart") or []:
        if conf[CONF_ID] == uart_id:
            return conf
    return None


def _validate_rx_pin(config):
    # The component reads the uart's RX pin, so it must be declared there.
    uart_conf = _uart_config(config[CONF_UART_ID], fv.full_config.get())
    if uart_conf is None or CONF_RX_PIN not in uart_conf:
        raise cv.Invalid(f"The uart '{config[CONF_UART_ID]}' needs an rx_pin")
    return config


# _validate_rx_pin runs first: the uart schema replaces uart_id in its output with the uart's
# config, after which the uart can no longer be looked up by id.
FINAL_VALIDATE_SCHEMA = cv.All(
    _validate_rx_pin,
    uart.final_validate_device_schema(
        "lg_controller", baud_rate=BAUD_RATE, require_tx=True, require_rx=True
    ),
)


async def to_code(config):
    # The component reads the uart's RX pin level to check that the bus is idle before sending.
    # Use the uart's own pin object: it only reads the level, so sharing it is safe.
    rx_pin_conf = _uart_config(config[CONF_UART_ID], CORE.config)[CONF_RX_PIN]
    rx_pin = await cg.get_variable(rx_pin_conf[CONF_ID])
    var = cg.new_Pvariable(config[CONF_ID], rx_pin)

    if TEMPERATURE_SENSOR in config:
        temperature_sensor = await cg.get_variable(config[TEMPERATURE_SENSOR])
        cg.add(var.set_temperature_sensor(temperature_sensor))
    if SLAVE in config:
        cg.add(var.set_slave(config[SLAVE]))
    if FAHRENHEIT in config:
        cg.add(var.set_fahrenheit(config[FAHRENHEIT]))

    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)


# A schema to use for all LG Controller entities, all LG Controller integrations must extend this!
CONF_LG_CONTROLLER_ID = "lg_controller_id"
ENTITY_ID = "entity_id"

LG_DEVICE_SCHEMA = cv.Schema(
    {
        cv.GenerateID(CONF_LG_CONTROLLER_ID): cv.use_id(LGControllerComponent),
        cv.Required(ENTITY_ID): cv.valid_name,
    }
)


async def register_lg_device(var, config):
    parent = await cg.get_variable(config[CONF_LG_CONTROLLER_ID])
    cg.add(var.set_lg_controller_parent(parent))

    cg.add(var.set_entity_id(config[ENTITY_ID]))
