#ifndef process_h

#define process_h

#include <unistd.h>
#include <unordered_map>
#include <stack>
#include <rkshell/types/process_struct.h>
#include <rkshell/tokenize.h>
#include <rkshell/types/ast_node.h>

namespace rkshell
{

    class Process_manager
    {
        private:
            Tokenizer _tokenizer;
            std::unordered_map<int, process_struct> process;
            std::stack<process_struct> s1, s2;
            bool is_background_process;

            
        public:
            int execute_process(const std::vector<std::string>& word_args, const std::vector<redirection>& redirects, int std_in_fd = -1, int std_out_fd = -1 );
            int execute_process_with_pipes(std::vector<std::vector<std::string>> commands,
                std::vector<std::vector<redirection>> redirects);
            int shell_process_id = getpid();
            int shell_process_grp_id = getpgid(getpid());
            int create_process(std::string command);
            int suspend_process(int job_id);
            int kill_process(int job_id);
            int make_process_background(int job_id);
            int make_process_foreground(int job_id);
            void sync_exited_process();

            void set_background_process();
            void reset_background_process();
            
    };


    struct process_exec
    {
        std::vector<std::string> tokens_list;
        bool is_background_process = false;

        process_exec(std::vector<std::string> tokens)
        {
            this->tokens_list = tokens;
            if(!tokens.empty() && tokens.back() == std::string("&"))
            {
                this->tokens_list.pop_back();
                is_background_process = true;
            }
                
        }

        bool is_valid_process()
        {
            return !this->tokens_list.empty();
        }


        const char* get_execute_command()
        {
            return this->tokens_list.front().c_str();
        }

        std::vector<char*> get_args()
        {
            std::vector<char *> args;
            for(auto &s : this->tokens_list)
                args.push_back(s.data());
            args.push_back(nullptr);   
            return args;
        }
    };
};

#endif