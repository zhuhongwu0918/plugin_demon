#include "plugin_interface.h"

// 插件实现的具体操作
int add(int a, int b) {
    return a + b;
}

// 必须实现的函数 - 返回插件信息
extern "C" PluginInfo get_plugin_info() {
    return {"Addition Plugin", &add};
}