#ifndef CLIENT_H
#define CLIENT_H

#include <iostream>
#include <utility>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <string>
#include <vector>

extern int rows;         // The count of rows of the game map.
extern int columns;      // The count of columns of the game map.
extern int total_mines;  // The count of mines of the game map.

// You MUST NOT use any other external variables except for rows, columns and total_mines.

/**
 * @brief The definition of function Execute(int, int, bool)
 *
 * @details This function is designed to take a step when player the client's (or player's) role, and the implementation
 * of it has been finished by TA. (I hope my comments in code would be easy to understand T_T) If you do not understand
 * the contents, please ask TA for help immediately!!!
 *
 * @param r The row coordinate (0-based) of the block to be visited.
 * @param c The column coordinate (0-based) of the block to be visited.
 * @param type The type of operation to a certain block.
 * If type == 0, we'll execute VisitBlock(row, column).
 * If type == 1, we'll execute MarkMine(row, column).
 * If type == 2, we'll execute AutoExplore(row, column).
 * You should not call this function with other type values.
 */
void Execute(int r, int c, int type);

namespace minesweeper_client {
std::vector<char> visible;
std::vector<std::vector<int>> neighbors;
struct Constraint {
  std::vector<int> cells;
  int mines;
};
struct Component {
  std::vector<int> cells;
  std::vector<Constraint> equations;
  std::vector<std::vector<int>> incidence;
  std::vector<int> value, need, left, trail;
  std::vector<long double> ways;
  std::vector<std::vector<long double>> mine_ways;
  int nodes = 0, limit = 200000, maximum;
  bool complete = true;

  bool Assign(int v, int x) {
    if (value[v] >= 0) return value[v] == x;
    value[v] = x;
    trail.push_back(v);
    bool valid = true;
    for (int e : incidence[v]) {
      need[e] -= x;
      --left[e];
      if (need[e] < 0 || need[e] > left[e]) valid = false;
    }
    return valid;
  }
  void Undo(int size) {
    while (int(trail.size()) > size) {
      int v = trail.back();
      trail.pop_back();
      for (int e : incidence[v]) {
        need[e] += value[v];
        ++left[e];
      }
      value[v] = -1;
    }
  }
  void Search() {
    if (++nodes > limit) { complete = false; return; }
    int start = trail.size();
    bool changed = true, valid = true;
    while (changed && valid) {
      changed = false;
      for (int e = 0; e < int(equations.size()) && valid; ++e) {
        if (!left[e] || (need[e] != 0 && need[e] != left[e])) continue;
        int x = need[e] != 0;
        for (int v : equations[e].cells) if (value[v] < 0) {
          changed = true;
          if (!Assign(v, x)) { valid = false; break; }
        }
      }
    }
    int mines = 0;
    for (int v : trail) mines += value[v];
    if (valid && mines <= maximum) {
      if (trail.size() == cells.size()) {
        ++ways[mines];
        for (int v : trail) if (value[v]) ++mine_ways[v][mines];
      } else {
        int best = -1;
        double score = -1;
        for (int v = 0; v < int(cells.size()); ++v) if (value[v] < 0) {
          double s = 0;
          for (int e : incidence[v]) s += 1.0 / left[e];
          if (s > score) { score = s; best = v; }
        }
        int branch = trail.size();
        for (int x = 0; x <= 1 && complete; ++x) {
          if (Assign(best, x)) Search();
          Undo(branch);
        }
      }
    }
    Undo(start);
  }
  void Enumerate(int remaining) {
    maximum = remaining;
    int n = cells.size();
    incidence.resize(n);
    value.assign(n, -1);
    ways.assign(n + 1, 0);
    mine_ways.assign(n, std::vector<long double>(n + 1, 0));
    for (int e = 0; e < int(equations.size()); ++e) {
      need.push_back(equations[e].mines);
      left.push_back(equations[e].cells.size());
      for (int v : equations[e].cells) incidence[v].push_back(e);
    }
    Search();
  }
};

std::vector<long double> Convolve(const std::vector<long double>& a,
                                  const std::vector<long double>& b, int cap) {
  std::vector<long double> result(std::min<int>(cap + 1, a.size() + b.size() - 1), 0);
  for (int i = 0; i < int(a.size()); ++i) if (a[i])
    for (int j = 0; j < int(b.size()) && i + j < int(result.size()); ++j)
      result[i + j] += a[i] * b[j];
  return result;
}
void Act(int cell, int type) { Execute(cell / columns, cell % columns, type); }
}

/**
 * @brief The definition of function InitGame()
 *
 * @details This function is designed to initialize the game. It should be called at the beginning of the game, which
 * will read the scale of the game map and the first step taken by the server (see README).
 */
void InitGame() {
  using namespace minesweeper_client;
  visible.assign(rows * columns, '?');
  neighbors.assign(rows * columns, {});
  for (int r = 0; r < rows; ++r) for (int c = 0; c < columns; ++c)
    for (int dr = -1; dr <= 1; ++dr) for (int dc = -1; dc <= 1; ++dc)
      if ((dr || dc) && r + dr >= 0 && r + dr < rows && c + dc >= 0 && c + dc < columns)
        neighbors[r * columns + c].push_back((r + dr) * columns + c + dc);
  int first_row, first_column;
  std::cin >> first_row >> first_column;
  Execute(first_row, first_column, 0);
}

/**
 * @brief The definition of function ReadMap()
 *
 * @details This function is designed to read the game map from stdin when playing the client's (or player's) role.
 * Since the client (or player) can only get the limited information of the game map, so if there is a 3 * 3 map as
 * above and only the block (2, 0) has been visited, the stdin would be
 *     ???
 *     12?
 *     01?
 */
void ReadMap() {
  for (char& c : minesweeper_client::visible) std::cin >> c;
}

/**
 * @brief The definition of function Decide()
 *
 * @details This function is designed to decide the next step when playing the client's (or player's) role. Open up your
 * mind and make your decision here! Caution: you can only execute once in this function.
 */
void Decide() {
  using namespace minesweeper_client;
  int size = rows * columns, remaining = total_mines;
  std::vector<int> unknown;
  std::vector<Constraint> equations;
  for (int i = 0; i < size; ++i) {
    if (visible[i] == '@') --remaining;
    if (visible[i] == '?') unknown.push_back(i);
    if (visible[i] < '0' || visible[i] > '8') continue;
    Constraint e;
    e.mines = visible[i] - '0';
    for (int v : neighbors[i]) {
      if (visible[v] == '@') --e.mines;
      if (visible[v] == '?') e.cells.push_back(v);
    }
    if (e.cells.empty()) continue;
    if (e.mines == 0) { Act(i, 2); return; }
    if (e.mines == int(e.cells.size())) { Act(e.cells[0], 1); return; }
    std::sort(e.cells.begin(), e.cells.end());
    equations.push_back(e);
  }
  if (unknown.empty()) return;
  if (!remaining || remaining == int(unknown.size())) {
    Act(unknown[0], remaining != 0); return;
  }
  // Subtract nested clues before invoking the more expensive model counter.
  for (const auto& a : equations) for (const auto& b : equations) {
    if (a.cells.size() >= b.cells.size()) continue;
    if (!std::includes(b.cells.begin(), b.cells.end(), a.cells.begin(), a.cells.end())) continue;
    int difference = b.mines - a.mines;
    if (difference != 0 && difference != int(b.cells.size() - a.cells.size())) continue;
    for (int v : b.cells) if (!std::binary_search(a.cells.begin(), a.cells.end(), v)) {
      Act(v, difference != 0); return;
    }
  }
  std::vector<int> parent(size), frontier(size, 0);
  std::iota(parent.begin(), parent.end(), 0);
  auto root = [&](int v) {
    while (v != parent[v]) { parent[v] = parent[parent[v]]; v = parent[v]; }
    return v;
  };
  for (const auto& e : equations) for (int v : e.cells) {
    frontier[v] = 1;
    parent[root(v)] = root(e.cells[0]);
  }
  std::vector<Component> components;
  std::vector<int> component_id(size, -1), local_id(size, -1), free_cells;
  for (int v : unknown) {
    if (!frontier[v]) { free_cells.push_back(v); continue; }
    int r = root(v);
    if (component_id[r] < 0) {
      component_id[r] = components.size();
      components.emplace_back();
    }
    auto& c = components[component_id[r]];
    local_id[v] = c.cells.size();
    c.cells.push_back(v);
  }
  for (auto e : equations) {
    int id = component_id[root(e.cells[0])];
    for (int& v : e.cells) v = local_id[v];
    components[id].equations.push_back(e);
  }
  bool exact = true;
  std::vector<long double> probability(size, (long double)remaining / unknown.size());
  for (auto& c : components) {
    c.Enumerate(remaining);
    exact &= c.complete;
    long double count = std::accumulate(c.ways.begin(), c.ways.end(), 0.0L);
    if (!count) { exact = false; continue; }
    for (int v = 0; v < int(c.cells.size()); ++v) {
      long double p = std::accumulate(c.mine_ways[v].begin(), c.mine_ways[v].end(), 0.0L) / count;
      if (c.complete && (p == 0 || p == 1)) { Act(c.cells[v], p == 1); return; }
      probability[c.cells[v]] = c.complete ? p : std::max(0.02L, std::min(0.98L, p));
    }
  }
  if (exact) {
    int count = components.size(), free_count = free_cells.size();
    std::vector<long double> binomial(std::min(free_count, remaining) + 1, 1);
    for (int k = 1; k < int(binomial.size()); ++k)
      binomial[k] = binomial[k - 1] * (free_count - k + 1) / k;
    std::vector<std::vector<long double>> prefix(count + 1), suffix(count + 1);
    prefix[0] = {1};
    suffix[count] = binomial;
    for (int i = 0; i < count; ++i) prefix[i + 1] = Convolve(prefix[i], components[i].ways, remaining);
    for (int i = count - 1; i >= 0; --i) suffix[i] = Convolve(components[i].ways, suffix[i + 1], remaining);
    long double total = remaining < int(suffix[0].size()) ? suffix[0][remaining] : 0;
    if (total > 0) {
      for (int i = 0; i < count; ++i) {
        auto outside = Convolve(prefix[i], suffix[i + 1], remaining);
        auto& c = components[i];
        for (int v = 0; v < int(c.cells.size()); ++v) {
          long double weight = 0;
          for (int k = 0; k < int(c.ways.size()); ++k)
            if (remaining >= k && remaining - k < int(outside.size()))
              weight += c.mine_ways[v][k] * outside[remaining - k];
          probability[c.cells[v]] = weight / total;
        }
      }
      if (free_count) {
        long double weight = 0;
        for (int k = 0; k < int(binomial.size()); ++k)
          if (remaining >= k && remaining - k < int(prefix[count].size()))
            weight += binomial[k] * prefix[count][remaining - k] * k / free_count;
        for (int v : free_cells) probability[v] = weight / total;
      }
    }
  }
  for (int v : unknown) {
    if (probability[v] < 1e-15L) { Act(v, 0); return; }
    if (probability[v] > 1 - 1e-15L) { Act(v, 1); return; }
  }
  // Prefer safe clicks, with a small bonus for likely zero expansion.
  int best = unknown[0], operation = 0;
  long double best_score = -1;
  for (int v : unknown) {
    long double p = probability[v], zero = 1;
    int clues = 0;
    for (int w : neighbors[v]) {
      if (visible[w] == '@') zero = 0;
      else if (visible[w] == '?') zero *= 1 - probability[w];
      else ++clues;
    }
    long double score = (1 - p) * (1 + 0.035L * zero + 0.001L * clues);
    if (score > best_score) { best_score = score; best = v; operation = 0; }
    // Correct flags contribute to partial credit as well as revealing constraints.
    if (p > best_score) { best_score = p; best = v; operation = 1; }
  }
  Act(best, operation);
}

#endif
