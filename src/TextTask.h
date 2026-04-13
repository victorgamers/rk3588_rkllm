#pragma once
#include "InferTask.h"
class TextTask : public InferTask
{
public:
    TextTask()
    {
    }

    ~TextTask()
    {
    }

    void setInputPrompt(const char *role, const char *prompt_str)
    {
        m_rkllm_input.input_type = RKLLM_INPUT_PROMPT;
        m_rkllm_input.role = role;
        m_rkllm_input.prompt_input = prompt_str;
        m_type = InferTaskType::TEXTTASK;
    }
};