#include "isoprocess.hpp"
#include <limits>

static bool nearby(double actual, double expected) {
    return std::abs(actual - expected) < 1e-8;
}

int main() {
    IsoProcess sim(10, 100, 20);
    const double baseTemperature = 293.15;
    sim.ApplySliderValue(20);
    if (!nearby(sim.GetPressureCurrent() * sim.GetVolumeCurrent(), 1000)
        || !nearby(sim.GetTemperCurrentK(), baseTemperature)) return 1;

    sim.SetIsoProcessType(IsoProcessType::e_isobaric);
    sim.ApplySliderValue(60);
    if (!nearby(sim.GetPressureCurrent(), 100)
        || !nearby(sim.GetVolumeCurrent() / sim.GetTemperCurrentK(), 10 / baseTemperature)) return 2;

    sim.SetIsoProcessType(IsoProcessType::e_isochoric);
    sim.ApplySliderValue(60);
    if (!nearby(sim.GetVolumeCurrent(), 10)
        || !nearby(sim.GetPressureCurrent() / sim.GetTemperCurrentK(), 100 / baseTemperature)) return 3;

    const double infinity = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    if (sim.AddManualExperimentStep(10, 100, -273.15)
        || sim.AddManualExperimentStep(10, 100, -300)
        || sim.AddManualExperimentStep(0, 100, 20)
        || sim.AddManualExperimentStep(10, -1, 20)
        || sim.AddManualExperimentStep(10, infinity, 20)
        || sim.AddManualExperimentStep(nan, 100, 20)
        || !sim.GetExperimentList().empty()) return 4;

    if (!sim.AddManualExperimentStep(12.5, 95, 25.5)
        || sim.GetExperimentList().size() != 1
        || !std::isfinite(sim.GetMeanInvariant())) return 5;
    return 0;
}
