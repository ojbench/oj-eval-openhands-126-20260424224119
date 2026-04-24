/**
 * Conway's Game of Life Implementation
 * This file implements the game of life simulator with RLE format support
 */
#pragma once

#include <iostream>
#include <set>
#include <string>
#include <sstream>

// Global variables
inline int row = -1, col = -1;
inline std::set<std::pair<int, int>> live_cells;

/**
 * Initialize function - reads the initial map from stdin
 */
inline void Initialize() {
  std::cin >> col >> row;
  std::cin.ignore(); // ignore newline after row/col
  
  live_cells.clear();
  
  std::string pattern;
  std::string line;
  
  // Read pattern until we find '!'
  while (std::getline(std::cin, line)) {
    pattern += line;
    if (line.find('!') != std::string::npos) {
      break;
    }
  }
  
  // Parse RLE pattern
  int current_row = 0;
  int current_col = 0;
  int num = 0;
  bool has_num = false;
  
  for (size_t i = 0; i < pattern.length(); i++) {
    char c = pattern[i];
    
    if (c >= '0' && c <= '9') {
      num = num * 10 + (c - '0');
      has_num = true;
    } else if (c == 'b') {
      // Dead cells
      int count = has_num ? num : 1;
      current_col += count;
      num = 0;
      has_num = false;
    } else if (c == 'o') {
      // Live cells
      int count = has_num ? num : 1;
      for (int j = 0; j < count; j++) {
        if (current_row < row && current_col < col) {
          live_cells.insert({current_row, current_col});
        }
        current_col++;
      }
      num = 0;
      has_num = false;
    } else if (c == '$') {
      // End of line
      int count = has_num ? num : 1;
      current_row += count;
      current_col = 0;
      num = 0;
      has_num = false;
    } else if (c == '!') {
      // End of pattern
      break;
    }
  }
}

/**
 * Count live neighbors for a cell at position (r, c)
 */
inline int CountNeighbors(int r, int c) {
  int count = 0;
  for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
      if (dr == 0 && dc == 0) continue;
      int nr = r + dr;
      int nc = c + dc;
      if (nr >= 0 && nr < row && nc >= 0 && nc < col) {
        if (live_cells.count({nr, nc})) {
          count++;
        }
      }
    }
  }
  return count;
}

/**
 * Tick function - simulates one step of the game
 */
inline void Tick() {
  std::set<std::pair<int, int>> new_live_cells;
  std::set<std::pair<int, int>> cells_to_check;
  
  // Add all live cells and their neighbors to check list
  for (const auto& cell : live_cells) {
    int r = cell.first;
    int c = cell.second;
    cells_to_check.insert(cell);
    for (int dr = -1; dr <= 1; dr++) {
      for (int dc = -1; dc <= 1; dc++) {
        int nr = r + dr;
        int nc = c + dc;
        if (nr >= 0 && nr < row && nc >= 0 && nc < col) {
          cells_to_check.insert({nr, nc});
        }
      }
    }
  }
  
  // Apply rules to all cells to check
  for (const auto& cell : cells_to_check) {
    int r = cell.first;
    int c = cell.second;
    int neighbors = CountNeighbors(r, c);
    bool is_alive = live_cells.count(cell);
    
    if (is_alive) {
      // Live cell survives with 2 or 3 neighbors
      if (neighbors == 2 || neighbors == 3) {
        new_live_cells.insert(cell);
      }
    } else {
      // Dead cell becomes alive with exactly 3 neighbors
      if (neighbors == 3) {
        new_live_cells.insert(cell);
      }
    }
  }
  
  live_cells = new_live_cells;
}

/**
 * PrintGame function - outputs the current map in RLE format
 */
inline void PrintGame() {
  std::cout << col << " " << row << std::endl;
  
  std::ostringstream oss;
  
  // Find last non-empty row
  int last_nonempty_row = -1;
  for (int r = row - 1; r >= 0; r--) {
    bool has_live = false;
    for (int c = 0; c < col; c++) {
      if (live_cells.count({r, c})) {
        has_live = true;
        break;
      }
    }
    if (has_live) {
      last_nonempty_row = r;
      break;
    }
  }
  
  // If no live cells, output simple pattern
  if (last_nonempty_row == -1) {
    oss << "!";
    std::cout << oss.str() << std::endl;
    return;
  }
  
  bool first_row = true;
  int prev_nonempty_row = -1;
  
  for (int r = 0; r <= last_nonempty_row; r++) {
    // Find last live cell in this row
    int last_live_col = -1;
    for (int c = col - 1; c >= 0; c--) {
      if (live_cells.count({r, c})) {
        last_live_col = c;
        break;
      }
    }
    
    // If row is empty, skip it
    if (last_live_col == -1) {
      continue;
    }
    
    // Output line separators for rows between previous and current
    if (!first_row) {
      int empty_rows = r - prev_nonempty_row - 1;
      int total_separators = empty_rows + 1; // +1 for the separator after prev row
      if (total_separators == 1) {
        oss << "$";
      } else {
        oss << total_separators << "$";
      }
    } else {
      // Output leading empty rows
      if (r > 0) {
        if (r == 1) {
          oss << "$";
        } else {
          oss << r << "$";
        }
      }
      first_row = false;
    }
    
    prev_nonempty_row = r;
    
    // Output this row
    int dead_count = 0;
    int live_count = 0;
    
    for (int c = 0; c <= last_live_col; c++) {
      bool is_alive = live_cells.count({r, c});
      
      if (is_alive) {
        // Output accumulated dead cells first
        if (dead_count > 0) {
          if (dead_count == 1) {
            oss << "b";
          } else {
            oss << dead_count << "b";
          }
          dead_count = 0;
        }
        live_count++;
      } else {
        // Output accumulated live cells first
        if (live_count > 0) {
          if (live_count == 1) {
            oss << "o";
          } else {
            oss << live_count << "o";
          }
          live_count = 0;
        }
        dead_count++;
      }
    }
    
    // Output remaining live cells
    if (live_count > 0) {
      if (live_count == 1) {
        oss << "o";
      } else {
        oss << live_count << "o";
      }
    }
  }
  
  oss << "!";
  std::cout << oss.str() << std::endl;
}

/**
 * GetLiveCell function - returns the number of live cells
 */
inline int GetLiveCell() {
  return live_cells.size();
}
