#pragma once
#include "rkllm.h"
enum InferTaskType
{
    NONE,
    TEXTTASK,
};

class InferTask
{
public:
    InferTask()
    {
    }
    ~InferTask()
    {
    }

    RKLLMInput getRKLLMInput()
    {
        return m_rkllm_input;
    }

    uint32_t getTaskId()
    {
        return taskId;
    }

public:
    uint32_t taskId;
    InferTaskType m_type;

protected:
    RKLLMInput m_rkllm_input;
};