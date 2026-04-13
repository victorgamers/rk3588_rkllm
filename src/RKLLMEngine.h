#pragma once
#include "rkllm.h"
#include "InferTaskManager.h"
class RKLLMEngine
{
public:
    RKLLMEngine(const char *model_path, int maxToken, int maxContext);
    ~RKLLMEngine();
    void initEngine();
    void runEngine();
    static int resultCallback(RKLLMResult *result, void *user_data, LLMCallState state);

private:
    LLMHandle m_handle;
    const char *m_modelPath;
    int m_maxTokens;
    int m_maxContext;
};
