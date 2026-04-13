#include <cstdio>
#include <thread>
#include "RKLLMEngine.h"
#include "InferTaskManager.h"
#include "TextTask.h"
#include "IntervalTime.h"

void runEngine(const char *model_path)
{
    printf("runEngine======================\n");
    RKLLMEngine engine(model_path, 1024, 2048);
    engine.initEngine();
    engine.runEngine();
}

void addTextTask()
{
    printf("addTextTask==============\n");
    IntervalTime::getInstance().setInterval(std::chrono::milliseconds(1000), []()
                                            {
    //printf("========================\n");
    TextTask task;
    task.setInputPrompt("role","请输出我每次提问的原文加上你的回答，告诉我现在的时间");
    InferTaskManager::getInstance().addTextInput(task); });
}

int main()
{
    InferTaskManager inferManager;
    printf("==================main====================\n");
    // const char *model_path = "/mnt/ssd/models/rkllm/TinyLlama-1.1B-Chat-v1.0_W8A8_RK3588.rkllm";
    const char *model_path = "/mnt/ssd/models/rkllm/DeepSeek-R1-Distill-Qwen-7B_W8A8_RK3588.rkllm";
    std::thread thread1(runEngine, model_path);
    std::thread thread2(addTextTask);
    thread1.join();
    thread2.join();
    printf("==================end=====================\n");
    return 0;
}