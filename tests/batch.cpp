// Local integration harness; the client receives only the printed public map.
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <sstream>
#include "client.h"
#include "generator.h"
#include "server.h"

void Execute(int r, int c, int type) {
  if (type == 0) VisitBlock(r, c);
  if (type == 1) MarkMine(r, c);
  if (type == 2) AutoExplore(r, c);
  std::ostringstream output;
  auto* old_output = std::cout.rdbuf(output.rdbuf());
  PrintMap();
  std::cout.rdbuf(old_output);
  std::istringstream input(output.str());
  auto* old_input = std::cin.rdbuf(input.rdbuf());
  ReadMap();
  std::cin.rdbuf(old_input);
}

int main() {
  int n, m, mines, distance;
  uint64_t seed;
  std::cin >> n >> m >> mines >> seed >> distance;
  InitSeed(seed);
  std::vector<double> scores;
  int wins = 0;
  auto start = std::chrono::steady_clock::now();
  for (int test = 0; test < 50; ++test) {
    std::ostringstream output;
    auto* old_output = std::cout.rdbuf(output.rdbuf());
    GenerateMap(n, m, mines, distance);
    std::cout.rdbuf(old_output);
    std::istringstream input(output.str());
    auto* old_input = std::cin.rdbuf(input.rdbuf());
    InitMap();
    InitGame();
    int steps = 0;
    while (!game_state && steps++ <= n * m) Decide();
    if (!game_state) return 1;
    std::cin.rdbuf(old_input);
    wins += game_state == 1;
    scores.push_back(game_state == 1 ? 1.0 :
        double(minesweeper_server::visited + minesweeper_server::marked) / (n * m));
  }
  std::sort(scores.begin(), scores.end());
  double score = std::accumulate(scores.begin() + 5, scores.end(), 0.0) / 45;
  double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
  std::cout << std::fixed << std::setprecision(4) << "score=" << score
            << " wins=" << wins << "/50 seconds=" << seconds << '\n';
}
