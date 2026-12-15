#ifndef job_process_h
#define jon_process_h
#include <rkshell/types/process_struct.h>

struct  job
{
    int job_id;
    int process_group_id;
    bool is_background;
    bool is_running;
    std::vector<process_struct> process_list;


    job(int job_id, int process_group, bool is_background, bool is_running, std::vector<process_struct> process_list)
    {
        this->job_id = job_id;
        this->process_group_id = process_group;
        this->is_background = is_background;
        this->is_running = is_running;
        this->process_list = process_list;
    }
};



#endif