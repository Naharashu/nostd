#pragma once


#include <string>
#include <spawn.h>
#include <sys/wait.h>
#include <system_error>
#include <vector>
extern char **environ;


namespace nostd::process {
    inline int run(const std::string& path, const std::vector<std::string>& args = {}) {
        std::vector<char*> argv;
        argv.reserve(args.size() + 2);
        argv.push_back(const_cast<char*>(path.c_str()));
        for (const auto& arg : args) {
            argv.push_back(const_cast<char*>(arg.c_str()));
        }
        argv.push_back(nullptr);
        pid_t p;

        int status = posix_spawnp(&p, path.c_str(), NULL, NULL, argv.data(), environ);
        if(status != 0) {
            throw std::system_error(status, std::generic_category(), "posix_spawnp failed");
        }
        int wstatus;
        if (waitpid(p, &wstatus, 0) < 0) {
            throw std::system_error(errno, std::generic_category(), "waitpid failed");
        }

        return WIFEXITED(wstatus) ? WEXITSTATUS(wstatus) : -1;
    }
}