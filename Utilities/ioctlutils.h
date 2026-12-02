#pragma once

#include <filesystem>
#include <optional>

#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>

namespace Utilities::Ioctl
{

template <typename T>
std::optional<T> ioctlIOR(const std::filesystem::path& deviceFilePath, unsigned long int ioctlNumber)
{
    std::optional<T> result;
    const int fd{open(deviceFilePath.c_str(), O_RDONLY)};

    if (fd > 0)
    {
        T temp;
        const long retVal{ioctl(fd, ioctlNumber, &temp)};

        if (retVal == 0)
        {
            result = temp;
        }

        close(fd);
    }

    return result;
}

/* The nullptr argument makes sense when passing a value is not required, i.e. only the IOCTL number is
   relevant (e.g. when a reset command is issued).

   For the same reason the default void template type has been chosen, so the type can be inferred
   when no value is explicitly passed by user (as it's not required).
*/

template <typename T = void>
bool ioctlIOW(const std::filesystem::path& deviceFilePath, unsigned long int ioctlNumber, T* value = nullptr)
{
    bool success{false};
    const int fd{open(deviceFilePath.c_str(), O_WRONLY)};

    if (fd > 0)
    {
        const long retVal{ioctl(fd, ioctlNumber, value)};
        close(fd);

        success = retVal == 0;
    }

    return success;
}

template <typename T>
bool ioctlIOWR(const std::filesystem::path& deviceFilePath, unsigned long int ioctlNumber, T& value)
{
    bool success{false};
    const int fd{open(deviceFilePath.c_str(), O_RDWR)};

    if (fd > 0)
    {
        size_t val{value};
        const long retVal{ioctl(fd, ioctlNumber, &val)};

        if (retVal == 0)
        {
            value = val;
            success = true;
        }

        close(fd);
    }

    return success;
}

} // namespace Utilities::Ioctl
