// bt_check.cpp - runs behaviour trees with BehaviorTree.CPP v3 and prints the result of every tick.
// Input (stdin): number of trees; per tree one line of XML, the number of leaves, then per leaf the script of return
// values (S, F, R; the last one repeats). Output: one line per tree, e.g. "RRS 3 0 2" = tick results + ticks per leaf.
#include <cassert>
#include <behaviortree_cpp_v3/bt_factory.h>
#include <iostream>
#include <sstream>
static std::vector<std::string> script;
static std::vector<int> count_;
struct Leaf : BT::StatefulActionNode {                 // asynchronous leaf: may return RUNNING
  Leaf(const std::string& n, const BT::NodeConfiguration& c) : BT::StatefulActionNode(n, c) {}
  static BT::PortsList providedPorts() { return {BT::InputPort<int>("id")}; }
  BT::NodeStatus next() {
    int i = getInput<int>("id").value(); const std::string& s = script[i];
    char c = s[std::min<size_t>(count_[i]++, s.size() - 1)];
    return c == 'S' ? BT::NodeStatus::SUCCESS : c == 'F' ? BT::NodeStatus::FAILURE : BT::NodeStatus::RUNNING;
  }
  BT::NodeStatus onStart() override { return next(); }
  BT::NodeStatus onRunning() override { return next(); }
  void onHalted() override {}
};
int main() {
  BT::BehaviorTreeFactory f; f.registerNodeType<Leaf>("Leaf");
  int n; std::cin >> n;
  for (int t = 0; t < n; ++t) {
    std::string xml; std::getline(std::cin >> std::ws, xml);
    int k; std::cin >> k; script.assign(k, ""); count_.assign(k, 0);
    for (auto& s : script) std::cin >> s;
    auto tree = f.createTreeFromText(xml); std::string out;
    for (int i = 0; i < 30; ++i) {
      auto r = tree.tickRoot();
      out += r == BT::NodeStatus::SUCCESS ? 'S' : r == BT::NodeStatus::FAILURE ? 'F' : 'R';
      if (r != BT::NodeStatus::RUNNING) break;
    }
    std::cout << out; for (int c : count_) std::cout << ' ' << c; std::cout << '\n';
  }
}
