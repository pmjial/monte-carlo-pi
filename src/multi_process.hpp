#pragma once

#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstdio>
#include <stdexcept>
#include <system_error>
#include <vector>

#include "src/monte_carlo.hpp"

namespace multi_process {
struct SharedMemGuard {
    void* ptr;
    size_t size;
    ~SharedMemGuard() { munmap(ptr, size); }
};

auto approximate_pi(std::uniform_random_bit_generator auto rng, size_t n, double r, uint p) -> double {
    if (p == 0) {
        throw std::invalid_argument("number of processes must be positive");
    }

    const size_t shm_size = static_cast<size_t>(p) * sizeof(double);
    void* mapped = mmap(nullptr, shm_size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (mapped == MAP_FAILED) {
        throw std::system_error(errno, std::generic_category(), "mmap failed");
    }

    SharedMemGuard guard{mapped, shm_size};
    auto* results = static_cast<double*>(mapped);

    std::fflush(nullptr);

    std::vector<pid_t> children;
    children.reserve(p);

    bool fork_failed = false;
    int saved_errno = 0;
    for (uint i = 0; i < p; i++) {
        decltype(rng) proc_rng{rng()};
        size_t proc_n = n / p + (i < n % p ? 1 : 0);

        pid_t pid = fork();
        if (pid == 0) {
            results[i] = monte_carlo(proc_rng, proc_n, r);
            _exit(0);
        }
        if (pid < 0) {
            fork_failed = true;
            saved_errno = errno;
            break;
        }
        children.push_back(pid);
    }

    bool child_failed = false;
    for (pid_t pid : children) {
        int status = 0;
        while (waitpid(pid, &status, 0) < 0) {
            if (errno != EINTR) {
                child_failed = true;
                break;
            }
        }
        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
            child_failed = true;
        }
    }

    if (fork_failed) {
        throw std::system_error(saved_errno, std::generic_category(), "fork failed");
    }
    if (child_failed) {
        throw std::runtime_error("child process failed");
    }

    double n_within_r = 0;
    for (uint i = 0; i < p; i++) {
        n_within_r += results[i];
    }

    return (4.0 * n_within_r / n);
}
}  // namespace multi_process
