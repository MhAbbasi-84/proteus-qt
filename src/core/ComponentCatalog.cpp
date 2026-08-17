#include "ComponentCatalog.h"

namespace Core {

QVector<ComponentCategory> ComponentCatalog::allCategories()
{
    return {
        ComponentCategory::Analog,
        ComponentCategory::Digital,
        ComponentCategory::PowerSources,
        ComponentCategory::InteractiveIO,
        ComponentCategory::Converters,
        ComponentCategory::Connectors,
    };
}

QVector<ComponentDefinition> ComponentCatalog::allComponents()
{
    return {
        // --- Analog: قطعات غیرفعال و نیمه‌هادی ---
        { "resistor",      "Resistor",       ComponentCategory::Analog, ComponentType::Resistor   },
        { "capacitor",     "Capacitor",      ComponentCategory::Analog, ComponentType::Capacitor  },
        { "inductor",      "Inductor",       ComponentCategory::Analog, ComponentType::Inductor   },
        { "diode",         "Diode",          ComponentCategory::Analog, ComponentType::Diode      },
        { "zener_diode",   "Zener Diode",    ComponentCategory::Analog, ComponentType::ZenerDiode },
        { "transistor",    "Transistor (NPN)", ComponentCategory::Analog, ComponentType::Transistor },

        // --- Digital: گیت‌های منطقی و فلیپ‌فلاپ ---
        { "and_gate",      "AND Gate",       ComponentCategory::Digital, ComponentType::ANDGate   },
        { "or_gate",       "OR Gate",        ComponentCategory::Digital, ComponentType::ORGate    },
        { "not_gate",      "NOT Gate",       ComponentCategory::Digital, ComponentType::NOTGate   },
        { "xor_gate",      "XOR Gate",       ComponentCategory::Digital, ComponentType::XORGate   },
        { "nand_gate",     "NAND Gate",      ComponentCategory::Digital, ComponentType::NANDGate  },
        { "d_flip_flop",   "D Flip-Flop",    ComponentCategory::Digital, ComponentType::DFlipFlop },

        // --- Power Sources: منابع اصلی انرژی/سیگنال مرجع ---
        { "battery",       "Battery (DC)",   ComponentCategory::PowerSources, ComponentType::Battery  },
        { "dc_source",     "DC Voltage Source", ComponentCategory::PowerSources, ComponentType::DCSource },
        { "ac_source",     "AC Voltage Source", ComponentCategory::PowerSources, ComponentType::ACSource },
        { "pulse_generator", "Clock Generator (Pulse)", ComponentCategory::PowerSources, ComponentType::PulseGenerator },
        { "ground",        "Ground (GND)",   ComponentCategory::PowerSources, ComponentType::Ground   },

        // --- Interactive & Simple Output: قطعات تعاملی و خروجی ساده ---
        { "switch",        "Switch",         ComponentCategory::InteractiveIO, ComponentType::Switch    },
        { "push_button",   "Push Button",    ComponentCategory::InteractiveIO, ComponentType::PushButton },
        { "led",           "LED",            ComponentCategory::InteractiveIO, ComponentType::LED       },
        { "seven_segment", "7-Segment Display", ComponentCategory::InteractiveIO, ComponentType::SevenSegmentDisplay },

        // --- Converters ---
        { "transformer",   "Transformer",    ComponentCategory::Converters, ComponentType::Transformer },

        // --- Connectors ---
        { "connector",     "Header Connector", ComponentCategory::Connectors, ComponentType::Connector },
    };
}

QVector<ComponentDefinition> ComponentCatalog::componentsInCategory(ComponentCategory category)
{
    QVector<ComponentDefinition> result;
    for (const ComponentDefinition &def : allComponents()) {
        if (def.category == category)
            result.append(def);
    }
    return result;
}

QString ComponentCatalog::categoryName(ComponentCategory category)
{
    switch (category) {
    case ComponentCategory::Analog:        return QStringLiteral("Analog");
    case ComponentCategory::Digital:       return QStringLiteral("Digital");
    case ComponentCategory::PowerSources:  return QStringLiteral("Power Sources");
    case ComponentCategory::InteractiveIO: return QStringLiteral("Interactive & Output");
    case ComponentCategory::Converters:    return QStringLiteral("Converters");
    case ComponentCategory::Connectors:    return QStringLiteral("Connectors");
    }
    return QStringLiteral("Unknown");
}

QColor ComponentCatalog::categoryColor(ComponentCategory category)
{
    switch (category) {
    case ComponentCategory::Analog:        return QColor(0x29, 0x80, 0xB9); // آبی
    case ComponentCategory::Digital:       return QColor(0x27, 0xAE, 0x60); // سبز
    case ComponentCategory::PowerSources:  return QColor(0xE7, 0x4C, 0x3C); // قرمز
    case ComponentCategory::InteractiveIO: return QColor(0xF1, 0xC4, 0x0F); // زرد/کهربایی
    case ComponentCategory::Converters:    return QColor(0x8E, 0x44, 0xAD); // بنفش
    case ComponentCategory::Connectors:    return QColor(0xD3, 0x54, 0x00); // نارنجی
    }
    return QColor(120, 120, 120);
}

ComponentDefinition ComponentCatalog::findById(const QString &id, bool *found)
{
    for (const ComponentDefinition &def : allComponents()) {
        if (def.id == id) {
            if (found) *found = true;
            return def;
        }
    }
    if (found) *found = false;
    return ComponentDefinition{};
}

} // namespace Core
