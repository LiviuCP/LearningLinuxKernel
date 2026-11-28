#include <cassert>
#include <functional>
#include <string_view>

#include "stopwatchloader.h"

#include "apputils.h"
#include "utils.h"

namespace StopWatch::Loader
{
namespace
{
constexpr std::string_view timeoutSignalerModuleName{"timeout_signaler"};

std::expected<bool, std::string> isTimeoutSignalerModuleInitiallyLoaded;

std::optional<std::string> loadRequiredKernelModulesImpl(
    std::function<std::optional<std::string>(const std::string_view)> loadKernelModuleCallback)
{
    std::optional<std::string> errorMessage;

    do
    {
        if (!loadKernelModuleCallback)
        {
            assert(false);
            errorMessage =
                "No loading function provided for kernel module " + std::string{timeoutSignalerModuleName} + "!";
            break;
        }

        isTimeoutSignalerModuleInitiallyLoaded = Utilities::isKernelModuleLoaded(timeoutSignalerModuleName);

        if (!isTimeoutSignalerModuleInitiallyLoaded.has_value())
        {
            errorMessage = isTimeoutSignalerModuleInitiallyLoaded.error();
            break;
        }

        if (!(*isTimeoutSignalerModuleInitiallyLoaded))
        {
            const std::optional<std::string> loadErrorMessage{loadKernelModuleCallback(timeoutSignalerModuleName)};

            if (loadErrorMessage.has_value())
            {
                errorMessage = *loadErrorMessage;
                break;
            }
        }
    } while (false);

    return errorMessage;
}

// for simplicity error logging will be skipped when unloading modules
static void unloadRequiredKernelModulesImpl()
{
    if (isTimeoutSignalerModuleInitiallyLoaded.has_value() && !(*isTimeoutSignalerModuleInitiallyLoaded))
    {
        (void)Utilities::unloadKernelModule(timeoutSignalerModuleName);
    }
}
} // namespace
} // namespace StopWatch::Loader

std::optional<std::string> StopWatch::Loader::loadRequiredKernelModules()
{
    return loadRequiredKernelModulesImpl(Utilities::App::loadKernelModule);
}

void StopWatch::Loader::unloadRequiredKernelModules()
{
    unloadRequiredKernelModulesImpl();
}
