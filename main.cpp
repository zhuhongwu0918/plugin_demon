#include <iostream>
#include <dlfcn.h>
#include <vector>
#include <string>
#include "plugin_interface.h"

int main() {
    // 1. 定义要加载的库路径
    std::vector<std::string> plugins = {
        "./plugins/add_plugin/libadd_plugin.so",
        "./plugins/multiply_plugin/libmultiply_plugin.so"   // 可以是绝对路径或相对路径
    };
    // plugin_path 库路径
    for (const auto& plugin_path : plugins) {
        // 2. 打开共享库；动态加载插件
        void* handle = dlopen(plugin_path.c_str(), RTLD_LAZY);
        // void* dlopen(const char* filename, int flags);
        // flags: 加载标志，常用值：
        // RTLD_LAZY: 延迟绑定，只在需要时解析符号（推荐）
        // RTLD_NOW: 立即解析所有符号
        // RTLD_GLOBAL: 使库的符号对后续加载的库可见
        // RTLD_LOCAL: 符号只对本库可见（默认）
        if (!handle) {
            std::cerr << "Cannot load plugin: " << dlerror() << std::endl;
            continue;
        }
        // 3. 清除之前可能存在的错误，每次调用 dlopen 或 dlsym 后都应检查错误，dlerror() 会返回最近一次错误的字符串描述，调用 dlerror() 会清除错误状态
        dlerror();

        // 获取插件信息函数
        auto get_info = reinterpret_cast<PluginInfo(*)()>(dlsym(handle, "get_plugin_info"));
        // void* dlsym(void* handle, const char* symbol);
        // handle: dlopen 返回的句柄
        // symbol: 要查找的符号名称（函数或变量名）
        // 返回符号地址，需要转换为正确的类型
        // 将找到的符号地址（void* 类型）转换为 PluginInfo(*)() 类型的无参数的函数指针，PluginInfo() 是一个函数
        if (!get_info) {
            std::cerr << "Cannot load symbol: " << dlerror() << std::endl;
            dlclose(handle);
            continue;
        }

        // 获取插件信息 定义一个对象，接受get_info指针
        PluginInfo info = get_info();

        // 使用插件功能
        int result = info.operation(5, 3);
        std::cout << "Plugin: " << info.name 
                  << ", Result: " << result << std::endl;

        // 关闭插件
        dlclose(handle);
    }

    return 0;
}