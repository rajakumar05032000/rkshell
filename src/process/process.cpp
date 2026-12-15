#include <unistd.h>
#include <rkshell/process.h>
#include <rkshell/types/process_struct.h>
#include <iostream>
#include <sys/wait.h>
#include <fcntl.h>
#include <rkshell/signal.h>

namespace rkshell
{

    std::vector<char *> convert_to_char_ptr(const std::vector<std::string>& word_args);

    int Process_manager::execute_process(const std::vector<std::string>& word_args, 
        const std::vector<redirection>& redirects, int std_in_fd, int std_out_fd)
    {
        int child_pid = fork();
        if(child_pid < 0 ) return 1;
        if(child_pid == 0) // child process
        {   
            if(std_out_fd != -1) dup2(std_out_fd, 1);
            if(std_in_fd != -1) dup2(std_in_fd, 0);
            for(redirection redirect : redirects)
            {
                int flags = 0;
                switch (redirect.kind)
                {
                    case TokenType::REDIRECT_IN:     flags = O_RDONLY; break;
                    case TokenType::REDIRECT_OUT:    flags = O_WRONLY | O_CREAT | O_TRUNC;  break;
                    case TokenType::REDIRECT_APPEND: flags = O_WRONLY | O_CREAT | O_APPEND; break;
                    default: _exit(1);
                }
                const int fd = open(redirect.target.c_str(), flags, 0666);
              
                if (fd == -1)
                {
                    std::fprintf(stderr, "rkshell: %s:\n",
                                redirect.target.c_str());
                    _exit(1);
                }
                if (dup2(fd, redirect.fd) == -1)        // dup2(old, new)
                {
                    std::perror("rkshell: dup2");
                    _exit(1);
                }
            }
            std::vector<char *> args = convert_to_char_ptr(word_args);
            setpgid(0, 0);
            reset_signal_to_def();
            execvp(args[0], args.data());
            perror("execvp failed for child process");
            _exit(127);
        }
        else
        {
            if(!is_background_process)
            {
                setpgid(child_pid, child_pid);
                tcsetpgrp(STDOUT_FILENO, child_pid);
                int check_status = 0;
                waitpid(child_pid, &check_status, WUNTRACED);
                tcsetpgrp(STDOUT_FILENO, shell_process_grp_id);
            }  
        }
        return 1;
    }


    int Process_manager::execute_process_with_pipes(std::vector<std::vector<std::string>> commands,
                std::vector<std::vector<redirection>> redirects)
    {
        int prev_read = -1;
        for(int i=0;i<commands.size();i++)
        {
            int fds[2] = {prev_read, -1};
            if (i + 1 < commands.size())
            {
                pipe(fds);
                fcntl(fds[0], F_SETFD, FD_CLOEXEC);
                fcntl(fds[1], F_SETFD, FD_CLOEXEC);
            }          
            execute_process(commands[i], redirects[i], prev_read, fds[1]);
            if(prev_read != -1) close(prev_read);
            if(fds[1] != -1) close(fds[1]);
            prev_read = fds[0];
        }
        return 1;
    }


    std::vector<char *> convert_to_char_ptr(const std::vector<std::string>& word_args)
    {
        std::vector<char *> res;
        res.reserve(word_args.size() + 1);
        for(const auto& word : word_args)
            res.push_back(const_cast<char*>(word.c_str()));
        res.push_back(nullptr);
        return res;
    }
    

    void Process_manager::sync_exited_process()
    {
        int pid = 0, status = 0;
        while((pid = waitpid(-1, &status, WNOHANG)) > 0) //non-blocking wait - for background process
        {
            process.erase(pid);
        }
    }

    void Process_manager::set_background_process()
    {
        this->is_background_process = true;
    }

     void Process_manager::reset_background_process()
    {
        this->is_background_process = false;
    }

    



   


    

};

