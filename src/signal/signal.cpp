#include <rkshell/signal.h>
#include <iostream>
#include <csignal>

void mute_signal()
{
    signal(SIGTTOU, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTSTP, SIG_IGN); 
    signal(SIGINT,  SIG_IGN);
}

void reset_signal_to_def()
{
    signal(SIGTTOU, SIG_DFL);
    signal(SIGTTIN, SIG_DFL);
    signal(SIGTSTP, SIG_DFL); 
    signal(SIGINT,  SIG_DFL);
}