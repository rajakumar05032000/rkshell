#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <vector>
#include <string>

#include <rkshell/types/ast_node.h>
#include <rkshell/process.h>

namespace rkshell
{
    class Executor
    {
        private:
            rkshell::Process_manager process_manager;

            int handle_process(const std::vector<std::string>& word_args,
                               const std::vector<redirection>& redirects);

            void flatten_pipeline(const AstNode* current_node,
                                  std::vector<std::vector<std::string>>& commands,
                                  std::vector<std::vector<redirection>>& redirects);

            int handle_pipeline(const AstNode* current_node);

        public:
            Executor(rkshell::Process_manager process_manager);

            int execute(const AstNode* current_node);
    };
}

#endif
