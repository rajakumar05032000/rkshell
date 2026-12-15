
#include <iostream>
#include <rkshell/signal.h>
#include <rkshell/process.h>
#include <rkshell/executor.h>
#include <rkshell/parser.h>




int main()
{
    mute_signal();
    rkshell::Process_manager process_manager;
    rkshell::Executor executor(process_manager);
    rkshell::Tokenizer tokenizer;
    rkshell::Parser parser;
    while(true)
    {  
        usleep(9999); 
        std::cout<<"rkshell$ ";
        std::string command ;
        std::getline(std::cin, command);
        if(command == "exit")
            break;
        std::vector<Token>  tokens = tokenizer.tokenize(command);
        std::unique_ptr<AstNode> ast = parser.parse_ast(tokens);
        executor.execute(ast.get());
        process_manager.reset_background_process();
        process_manager.sync_exited_process();
        
    }

    return 0;
}

