#include <rkshell/executor.h>

namespace rkshell
{
    Executor::Executor(rkshell::Process_manager process_manager)
    {
        this->process_manager = process_manager;
    }

    int Executor::handle_process(const std::vector<std::string>& word_args,
                                 const std::vector<redirection>& redirects)
    {
        return process_manager.execute_process(word_args, redirects);
    }

    void Executor::flatten_pipeline(const AstNode* current_node,
                                    std::vector<std::vector<std::string>>& commands,
                                    std::vector<std::vector<redirection>>& redirects)
    {
        if (current_node->node_type == AstNodeType::PIPELINE)
        {
            flatten_pipeline(current_node->left.get(), commands, redirects);
            flatten_pipeline(current_node->right.get(), commands, redirects);
        }
        else
        {
            commands.push_back(current_node->word_args);
            redirects.push_back(current_node->redirects);
        }
    }

    int Executor::handle_pipeline(const AstNode* current_node)
    {
        std::vector<std::vector<std::string>> commands;
        std::vector<std::vector<redirection>> redirects;
        flatten_pipeline(current_node, commands, redirects);
        return process_manager.execute_process_with_pipes(commands, redirects);
    }

    int Executor::execute(const AstNode* current_node)
    {
        int exit_code = 0;

        switch (current_node->node_type)
        {
            case AstNodeType::AND :
                exit_code = execute(current_node->left.get());
                if (exit_code != 0) return exit_code;
                exit_code = execute(current_node->right.get());
                return exit_code;

            case AstNodeType::OR :
                exit_code = execute(current_node->left.get());
                if (exit_code == 0) return 0;
                exit_code = execute(current_node->right.get());
                return exit_code;

            case AstNodeType::COMMAND :
                return handle_process(current_node->word_args, current_node->redirects);

            case AstNodeType::BACKGROUND :
                process_manager.set_background_process();
                return execute(current_node->left.get());

            case AstNodeType::PIPELINE :
                return handle_pipeline(current_node);

            default:
                break;
        }
        return 1;
    }
}
