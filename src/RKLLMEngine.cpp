
#include "RKLLMEngine.h"
#include <cstring>
#include <iostream> // 必须加
#include <fstream>  // 必须加
#include <cstddef>
#include "InferTaskManager.h"
RKLLMEngine::RKLLMEngine(const char *model_path, int maxToken, int maxContext) : m_modelPath(model_path), m_maxTokens(maxToken),
                                                                                 m_maxContext(maxContext), m_handle(NULL)
{
}

RKLLMEngine::~RKLLMEngine()
{
    if (m_handle)
    {
        rkllm_destroy(m_handle);
    }
}

void RKLLMEngine::initEngine()
{
    RKLLMParam param = rkllm_createDefaultParam();
    param.model_path = m_modelPath;
    param.top_k = 1;
    param.top_p = 0.95;
    param.temperature = 0.8;
    param.repeat_penalty = 1.1;
    param.frequency_penalty = 0.0;
    param.presence_penalty = 0.0;
    param.max_new_tokens = m_maxTokens;
    param.max_context_len = m_maxContext;
    param.extend_param.base_domain_id = 0;
    param.extend_param.embed_flash = 1;
    rkllm_init(&m_handle, &param, RKLLMEngine::resultCallback);
}

void RKLLMEngine::runEngine()
{
    RKLLMInferParam rkllm_infer_params;
    memset(&rkllm_infer_params, 0, sizeof(RKLLMInferParam));
    rkllm_infer_params.mode = RKLLM_INFER_GENERATE;
    rkllm_infer_params.keep_history = 0;
    while (true)
    {
        InferTask task = InferTaskManager::getInstance().getTask();
        if (task.m_type == InferTaskType::TEXTTASK)
        {
            RKLLMInput input = task.getRKLLMInput();
            rkllm_run(m_handle, &input, &rkllm_infer_params, NULL);
        }
        printf("runEngine=============\n");
    }
}

int RKLLMEngine::resultCallback(RKLLMResult *result, void *user_data, LLMCallState state)
{
    if (state == RKLLM_RUN_FINISH)
    {
        printf("\n");
    }
    else if (state == RKLLM_RUN_ERROR)
    {
        printf("\\run error\n");
    }
    else if (state == RKLLM_RUN_WAITING)
    {
        // 如果卡在这里很久，说明正在解码多字节字符（如汉字）
        printf("%s", result->text);
    }
    else if (state == RKLLM_RUN_NORMAL)
    {
        if (result->last_hidden_layer.embd_size != 0 && result->last_hidden_layer.num_tokens != 0)
        {
            int data_size = result->last_hidden_layer.embd_size * result->last_hidden_layer.num_tokens * sizeof(float);
            printf("\ndata_size:%d", data_size);
            std::ofstream outFile("last_hidden_layer.bin", std::ios::binary);
            if (outFile.is_open())
            {
                outFile.write(reinterpret_cast<const char *>(result->last_hidden_layer.hidden_states), data_size);
                outFile.close();
                std::cout << "Data saved to output.bin successfully!" << std::endl;
            }
            else
            {
                std::cerr << "Failed to open the file for writing!" << std::endl;
            }
        }
        printf("%s", result->text);
    }
}
