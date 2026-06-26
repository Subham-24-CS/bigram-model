#include "BigramModel.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <cstdlib>

using namespace std;

const unordered_set<string> STOPWORDS = {"the", "and", "is", "in", "to", "of", "a", "it", "that", "for"};

BigramLanguageModel::BigramLanguageModel(int initial_size, double load_threshold) 
    : table_size(initial_size), unique_bigrams(0), total_bigrams_inserted(0), 
      collision_count(0), max_load_factor(load_threshold) {
    hash_table.resize(table_size);
}

int BigramLanguageModel::h1(const string& word) const {
    unsigned long hash = 5381; 
    for (char c : word) {
        hash = ((hash << 5) + hash) + c; 
    }
    return hash % table_size; 
    
}

bool BigramLanguageModel::is_stopword(const string& word) const {
    return STOPWORDS.find(word) != STOPWORDS.end();
}

string BigramLanguageModel::to_lowercase(const string& str) const {
    string result = str;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

vector<string> BigramLanguageModel::tokenize(const string& line, bool remove_stopwords) const {
    vector<string> tokens;
    istringstream iss(line);
    string word;
    
    while (iss >> word) {
        word = to_lowercase(word);
        string w = "";
        for (char c : word) {
            if (isalnum(c)) w += c;
        }
        word = w;
        if (word.empty()) continue;
        if (remove_stopwords && is_stopword(word)) continue;
        tokens.push_back(word);
    }
    return tokens;
}

void BigramLanguageModel::rehash() {
    int old_size = table_size;
    table_size *= 2;
    
    vector<vector<BigramEntry>> old_table = move(hash_table);
    
    hash_table.clear();
    hash_table.resize(table_size);
    
    collision_count = 0;
    unique_bigrams = 0;
    
    for (int i = 0; i < old_size; i++) {
        for (const auto& entry : old_table[i]) {
            int idx = h1(entry.w1);
            auto& bucket = hash_table[idx];
            
            bool found = false;
            for (auto& item : bucket) {
                if (item.w1 == entry.w1 && item.w2 == entry.w2) {
                    item.count += entry.count;
                    found = true;
                    break;
                }
            }
            
            if (!found) {
                if (!bucket.empty() && bucket.back().w1 != entry.w1) {
                    collision_count++;
                }
                bucket.push_back(entry);
                unique_bigrams++;
            }
        }
    }
}

string BigramLanguageModel::select_random_weighted(const vector<WordCount>& choices) const {
    if (choices.empty()) return "";
    
    int n = choices.size();
    vector<int> prefix_sum(n);
    prefix_sum[0] = choices[0].count;
    for (int i = 1; i < n; i++) {
        prefix_sum[i] = choices[i].count + prefix_sum[i-1];
    }
    
    int total = prefix_sum[n-1];
    int rnd = rand() % total + 1;
    auto it = lower_bound(prefix_sum.begin(), prefix_sum.end(), rnd);
    int idx = distance(prefix_sum.begin(), it);
    return choices[idx].word;
}

void BigramLanguageModel::insert_bigram(const string& w1, const string& w2) {
    if (static_cast<double>(unique_bigrams) / table_size >= max_load_factor) {
        rehash();
    }

    int idx = h1(w1);
    auto& bucket = hash_table[idx];
    
    for (auto& entry : bucket) {
        if (entry.w1 == w1 && entry.w2 == w2) {
            entry.count++;
            total_bigrams_inserted++;
            return;
        }
    }

    if (!bucket.empty()) {
        collision_count++;
    }
    
    bucket.push_back(BigramEntry(w1, w2, 1));
    unique_bigrams++;
    total_bigrams_inserted++;
}

void BigramLanguageModel::ingest_corpus(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Cannot open file " << filename << endl;
        return;
    }
    
    string line;
    while (getline(file, line)) {
        vector<string> words = tokenize(line);
        if (words.size() < 2) continue;
        
        for (size_t i = 0; i <= words.size() - 2; i++) {
            insert_bigram(words[i], words[i+1]);
        }
    }
    file.close();
}

int BigramLanguageModel::get_bigram_count(const string& w1, const string& w2) const {
    int idx = h1(w1);
    for (const auto& entry : hash_table[idx]) {
        if (entry.w1 == w1 && entry.w2 == w2) {
            return entry.count;
        }
    }
    return 0;
}

vector<WordCount> BigramLanguageModel::top_k_next(const string& w1, int k) const {
    vector<WordCount> matches;
    int idx = h1(w1);
    
    for (const auto& entry : hash_table[idx]) {
        if (entry.w1 == w1) {
            matches.push_back(WordCount(entry.w2, entry.count));
        }
    }
    
    sort(matches.begin(), matches.end());
    
    vector<WordCount> results;
    int limit = min(k, static_cast<int>(matches.size()));
    for (int m = 0; m < limit; m++) {
        results.push_back(matches[m]);
    }
    return results;
}

vector<BigramCount> BigramLanguageModel::most_frequent_bigrams(int k) const {
    vector<BigramCount> all_entries;
    for (int i = 0; i < table_size; i++) {
        for (const auto& entry : hash_table[i]) {
            all_entries.push_back(BigramCount(entry.w1, entry.w2, entry.count));
        }
    }
    
    sort(all_entries.begin(), all_entries.end());
    
    vector<BigramCount> results;
    int limit = min(k, static_cast<int>(all_entries.size()));
    for (int m = 0; m < limit; m++) {
        results.push_back(all_entries[m]);
    }
    return results;
}

string BigramLanguageModel::generate_text(const string& start_word, int length) const {
    string result = start_word;
    string curr = start_word;
    
    for (int i = 1; i < length; i++) {
        vector<WordCount> choices = top_k_next(curr, 10);
        if (choices.empty()) break;
        
        string next = select_random_weighted(choices);
        result += " " + next;
        curr = next;
    }
    return result;
}

void BigramLanguageModel::report_statistics() const {
    int max_chain_length = 0;
    int occupied_buckets = 0;
    
    for (int i = 0; i < table_size; i++) {
        int size = hash_table[i].size();
        if (size > max_chain_length) max_chain_length = size;
        if (size > 0) occupied_buckets++;
    }
    
    double current_load = static_cast<double>(unique_bigrams) / table_size;
    
    cout << "==================================================" << endl;
    cout << "BIGRAM HASH TABLE STATISTICS" << endl;
    cout << "==================================================" << endl;
    cout << "Current Table Capacity:     " << table_size << endl;
    cout << "Total Tokens Processed:     " << total_bigrams_inserted << endl;
    cout << "Unique Bigrams Tracked:     " << unique_bigrams << endl;
    cout << "Collisions Logged:          " << collision_count << endl;
    cout << fixed << setprecision(4);
    cout << "Calculated Load Factor:     " << current_load << " (Threshold: " << max_load_factor << ")" << endl;
    cout << "Maximum Bucket Chain Depth: " << max_chain_length << endl;
    cout << "==================================================" << endl;
}