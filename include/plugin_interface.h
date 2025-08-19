// plugin_interface.h
#pragma once
#include <string>

// 定义插件操作接口
typedef int (*OperationFunc)(int, int);

// 插件信息结构
struct PluginInfo {
    const char* name;
    OperationFunc operation;
};


// 插件必须实现的函数 - 用于获取插件信息 返回插件类或函数的指针
extern "C" PluginInfo get_plugin_info();