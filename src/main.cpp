#include "BigramModel.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(0));
    cout << "Bigram Language Model" << endl;
    
    BigramLanguageModel model(50, 0.75);
    
    cout << "\nIngesting corpus data..." << endl;
    model.ingest_corpus("data/corpus.txt");
    cout << "Corpus parsing complete!\n" << endl;
    
    model.report_statistics();
    
    cout << "\nTop 5 words after 'climate':" << endl;
    auto next_words = model.top_k_next("climate", 5);
    for (const auto& wc : next_words) {
        cout << "  " << wc.word << ": " << wc.count << endl;
    }
    cout << "\nTop 10 Most Frequent Bigrams in Corpus:" << endl;
    auto top_bigrams = model.most_frequent_bigrams(10);
    for (size_t i = 0; i < top_bigrams.size(); i++) {
        cout << "  " << (i + 1) << ". ('" << top_bigrams[i].w1 << "', '" 
             << top_bigrams[i].w2 << "'): " << top_bigrams[i].count << endl;
    }
    
    cout << "\n==================================================" << endl;
    cout << "PROBABILISTIC TEXT GENERATION OUTPUT" << endl;
    cout << "==================================================" << endl;
    
    vector<string> seeds = {"climate", "life", "world"};
    for (const string& seed : seeds) {
        string generated = model.generate_text(seed, 15);
        cout << "\nSeed -> '" << seed << "':\n  \"" << generated << "\"" << endl;
    }
    
    return 0;
}