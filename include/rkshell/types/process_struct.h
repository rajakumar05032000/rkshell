#ifndef process_struct_h

#define process_struct_h

#include <rkshell/types/process_state.h>
#include <vector>
#include <string>

struct process_struct
{
    long process_id;
    process_state p_state;
    std::vector<std::string> command_list;

    process_struct(long p_id, std::vector<std::string> command_list)
    {
        this->p_state = RUNNING;
        this->process_id = p_id;
        this->command_list = command_list;
    }

};

#endif