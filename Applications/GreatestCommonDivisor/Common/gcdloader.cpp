#include "gcdloader.h"
#include "gcdloader_impl.h"

#include "apputils.h"

std::optional<std::string> GCD::Loader::loadRequiredKernelModules()
{
    return loadRequiredKernelModulesImpl(Utilities::App::loadKernelModule);
}

void GCD::Loader::unloadRequiredKernelModules()
{
    unloadRequiredKernelModulesImpl();
}
