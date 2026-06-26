# Bigram Language Model

A production-grade, object-oriented C++ implementation of a Bigram Language Model powered by a custom-engineered **Dynamic Adjacency Hash Table**. This engine is optimized for high-efficiency natural language text tokenization, localized structural bigram tracking, and real-time probabilistic text generation.

## 🚀 Key Architectural Features

* **$O(1)$ Directional Prefix Lookups:** Re-engineered from a traditional 2D grid matrix layout into an Adjacency-List-style Hash Table. By hashing the prefix word ($w_1$), the engine restricts follow-up searches to a localized bucket chain, optimizing value distribution scanning down to $O(1)$ operational complexity per dimension.
* **Dynamic Rehashing Engine:** To guarantee balanced structural distribution and mitigate collision clusters, the internal table automatically doubles its allocation capacity and fully rehashes all items once the unique bigram density surpasses a strict load factor threshold of `0.75`.
* **Algorithmic Text Generation:** Features a probabilistic text path generator utilizing cumulative frequency distribution prefix sums coupled with an $O(\log N)$ logarithmic binary search selector (`std::lower_bound`).
* **Robust NLP Streaming Pipeline:** Includes a lightweight, streaming text preprocessing pipeline that automatically handles punctuation cleaning, uniform case normalization, and configurable stop-word filtering.

---

## Project Directory Structure

```text
bigram-language-model/
├── src/
│   ├── main.cpp          
│   ├── BigramModel.cpp   
│   └── BigramModel.hpp   
├── data/
│   └── corpus.txt        
├── CMakeLists.txt        
├── .gitignore            
└── README.md             
```

## Compilation and Execution
### Prerequisites
Ensure you have a modern C++ compiler supporting C++17 and CMake (3.10+) installed.
### Build Steps
Run the following standard build routine from the project root directory:
```text
cmake -B build
cmake --build build
```
### Running the Engine
Execute the compiled binary directly from the root directory to ensure relative text data paths resolve correctly:
```text
./build/bigram_lm
```
## Sample Execution details
When running on standard data corpora, the system profiles structural performance diagnostics before displaying generation paths:
```text
Bigram Language Model

Ingesting corpus data...
Corpus parsing complete!

==================================================
BIGRAM HASH TABLE STATISTICS
==================================================
Current Table Capacity:     25600
Total Tokens Processed:     16059
Unique Bigrams Tracked:     12352
Collisions Logged:          2530
Calculated Load Factor:     0.4825 (Threshold: 0.7500)
Maximum Bucket Chain Depth: 155
==================================================

Top 5 words after 'climate':
  change: 108
  system: 9
  models: 7
  model: 4
  justice: 3

Top 10 Most Frequent Bigrams in Corpus:
  1. ('climate', 'change'): 108
  2. ('greenhouse', 'gas'): 77
  3. ('greenhouse', 'gases'): 66
  4. ('greenhouse', 'effect'): 61
  5. ('global', 'warming'): 50
  6. ('gas', 'emissions'): 48
  7. ('carbon', 'dioxide'): 47
  8. ('such', 'as'): 40
  9. ('longwave', 'radiation'): 35
  10. ('surface', 'temperature'): 29

==================================================
PROBABILISTIC TEXT GENERATION OUTPUT
==================================================

Seed -> 'climate':
  "climate change are also be necessary by 2050 retrofitting existing buildings industry 21960 gtc 802220"

Seed -> 'life':
  "life cycle emissions have net warming by surface than today countries have been observed first"

Seed -> 'world':
  "world bank estimates between countries have less active act as co2 concentrations ocean has had"
```