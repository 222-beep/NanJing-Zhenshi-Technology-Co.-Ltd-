#include "rpc_client.h"
#include "robot_init.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    const std::string robot_ip = "192.168.11.11";

    // 连接控制器（见 robot_init.h）
    auto client_ptr = connect_robot(robot_ip);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // 发送初始化指令（按需取消注释；初始化指令序列见 robot_init.h）
    // send_rpcsy<RespDemo>(client, make_init_cmds(false, true), 1000);

    // 第一条SubLoop指令
    vector<string> first_subloop_cmds = {
        "{SubLoop --exec={Recover}||SubLoop --exec={Recover}}",
    };

    // 第一条指令必须是异步，且timeout必须设置得足够大，否则后续指令会被丢弃
    // send_rpcAsy(client, first_subloop_cmds, 1000);

    vector<string> your_old_cmds = {
        "{MoveAbsJ||MoveAbsJ}",
    };

    // 示例指令列表，替换为你需要测试的指令（双模型）
    vector<string> your_cmds = {
        "{SubLoop --exec=Recover||SubLoop --exec=Recover}",
        "{SubLoop --exec=MoveAbsJ||SubLoop --exec=MoveAbsJ}",
        "{SubLoop --exec=exit||SubLoop --exec=exit}",
        "{SubLoop --exec||SubLoop --exec}",
    };

    // 普通异步RPC调用示例
    // send_rpcAsy(client, your_old_cmds, 1000);

    // 主循环发送运动指令
    while (true) {
        cerr << "Input commands: " << endl;
        cin >> ws; // 清除输入缓冲区中的空白字符
        string input_cmd;
        getline(cin, input_cmd);
        your_cmds.clear();
        your_cmds.push_back(input_cmd);
        // send_rpcsy<RespDemo>(client, your_cmds, 5000);
        send_rpcAsy(client, your_cmds, 3000);
    }

    return 0;
}