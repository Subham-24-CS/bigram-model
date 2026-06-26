#ifndef BIGRAM_MODEL_HPP
#define BIGRAM_MODEL_HPP

#include <string>
#include <vector>
#include <unordered_set>

extern const std::unordered_set<std::string> STOPWORDS;

struct BigramEntry {
    std::string w1;
    std::string w2;
    int count;
    
    BigramEntry(const std::string& word1, const std::string& word2, int c = 1)
        : w1(word1), w2(word2), count(c) {}
};

struct WordCount {
    std::string word;
    int count;
    
    WordCount(const std::string& w, int c) : word(w), count(c) {}
    
    bool operator<(const WordCount& other) const {
        return count > other.count; 
    }
};

struct BigramCount {
    std::string w1;
    std::string w2;
    int count;
    
    BigramCount(const std::string& word1, const std::string& word2, int c)
        : w1(word1), w2(word2), count(c) {}
    
    bool operator<(const BigramCount& other) const {
        return count > other.count;  
    }
};

class BigramLanguageModel {
private:
    int table_size;
    int unique_bigrams;
    int total_bigrams_inserted;
    int collision_count;
    double max_load_factor;

    std::vector<std::vector<BigramEntry>> hash_table;

    int h1(const std::string& word) const;
    bool is_stopword(const std::string& word) const;
    std::string to_lowercase(const std::string& str) const;
    std::vector<std::string> tokenize(const std::string& line, bool remove_stopwords = true) const;
    void rehash();
    std::string select_random_weighted(const std::vector<WordCount>& choices) const;

public:
    BigramLanguageModel(int initial_size = 100, double load_threshold = 0.75);

    void insert_bigram(const std::string& w1, const std::string& w2);
    void ingest_corpus(const std::string& filename);
    int get_bigram_count(const std::string& w1, const std::string& w2) const;
    std::vector<WordCount> top_k_next(const std::string& w1, int k) const;
    std::vector<BigramCount> most_frequent_bigrams(int k) const;
    std::string generate_text(const std::string& start_word, int length) const;
    void report_statistics() const;
};

#endif 