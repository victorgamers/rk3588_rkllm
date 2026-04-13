#include "InferTaskManager.h"
InferTaskManager::InferTaskManager() : input_tasks(10)
{
}

InferTaskManager::~InferTaskManager()
{
}

void InferTaskManager::addTextInput(TextTask task)
{
    input_tasks.push(task);
}

InferTask InferTaskManager::getTask()
{
    return input_tasks.pop();
}

int InferTaskManager::getTaskLen()
{
    return input_tasks.getQueueLen();
}

InferTaskManager &InferTaskManager::getInstance()
{
    static InferTaskManager g_inferTaskManager;
    return g_inferTaskManager;
}
