#pragma once
#include "utils.h"
#include "TextTask.h"
class InferTaskManager
{
public:
    InferTaskManager();
    ~InferTaskManager();
    void addTextInput(TextTask task);
    InferTask getTask();
    int getTaskLen();
    static InferTaskManager &getInstance();

private:
    SafeQueue<InferTask> input_tasks;
};