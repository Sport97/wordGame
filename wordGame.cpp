#include <cctype>   // character checks/conversion: isalpha, tolower
#include <cstdlib>  // utilities: rand, srand
#include <ctime>    // time functions: time()
#include <iostream> // input/output: cout, cin, getline
#include <set>      // store letters used
#include <string>   // string handling
#include <vector>   // store word list/guess history

using namespace std;

class WordGame
{
public:
    WordGame(string answer, int maxAttempts)
        : answer_(answer), maxAttempts_(maxAttempts)
    {
        // Set word to lowercase
        for (char &c : answer_)
            c = (char)tolower((unsigned char)c);
    }

    void play()
    {
        cout << "\nWord Game C++\n";
        cout << "Length: " << answer_.size() << "  Attempts: " << maxAttempts_ << "\n";
        cout << "Legend: G = Green, Y = Yellow, . = Not in word";

        while ((int)guesses_.size() < maxAttempts_)
        {
            printBoard();
            printLettersUsed();

            // Read a valid guess as letters only, correct length
            string guess;
            while (true)
            {
                cout << "\nGuess #" << (guesses_.size() + 1) << ": ";
                getline(cin, guess);

                // Convert to lowercase and validate as letters-only
                bool ok = (guess.size() == answer_.size());
                for (char &ch : guess)
                {
                    ch = (char)tolower((unsigned char)ch);
                    if (!isalpha((unsigned char)ch))
                        ok = false;
                }

                if (!ok)
                {
                    cout << "Invalid guess. Must be exactly " << answer_.size()
                         << " letters (A-Z only).\n";
                    continue;
                }
                break;
            }

            // Store the guess
            string res = store(guess);

            // Save to history so it prints next loop
            guesses_.push_back(guess);
            results_.push_back(res);

            // Track letters used
            for (char c : guess)
                used_.insert(c);

            // Win check
            if (guess == answer_)
            {
                printBoard();
                cout << "\nYou got it in " << guesses_.size() << " attempt(s)\n";
                cout << "Answer word: " << answer_ << "\n";
                return;
            }
        }

        printBoard();
        cout << "\nOut of attempts.\nAnswer word: " << answer_ << "\n";
    }

private:
    string answer_;
    int maxAttempts_;

    set<char> used_;         // Letters used
    vector<string> guesses_; // Previous guesses
    vector<string> results_; // Matching result strings

    // Pass 1: mark greens; count remaining letters in answer
    // Pass 2: mark yellows only if that letter is still available
    string store(const string &guess) const
    {
        int n = (int)answer_.size();
        string res(n, '.');
        vector<int> remain(26, 0);

        // Pass 1: Greens = count leftover answer letters
        for (int i = 0; i < n; ++i)
        {
            if (guess[i] == answer_[i])
            {
                res[i] = 'G';
            }
            else
            {
                remain[answer_[i] - 'a']++;
            }
        }

        // Pass 2: Yellows = only if the letter is still remaining
        for (int i = 0; i < n; ++i)
        {
            if (res[i] == 'G')
                continue;
            int idx = guess[i] - 'a';
            if (remain[idx] > 0)
            {
                res[i] = 'Y';
                remain[idx]--;
            }
        }

        return res;
    }

    // Print positions and all previous guesses
    void printBoard() const
    {
        // History
        for (size_t r = 0; r < guesses_.size(); ++r)
        {
            for (size_t i = 0; i < guesses_[r].size(); ++i)
                cout << guesses_[r][i] << (i + 1 < guesses_[r].size() ? ' ' : '\n');

            for (size_t i = 0; i < results_[r].size(); ++i)
                cout << results_[r][i] << (i + 1 < results_[r].size() ? ' ' : '\n');
        }
    }

    void printLettersUsed() const
    {
        for (char c : used_)
            cout << c << ' ';
        cout << "\n";
    }
};

int main()
{
    vector<string> words = {
        "freak", "dusky", "cruel", "flaky", "jumbo", "allot",
        "spiny", "cigar", "weigh", "chide", "swoop", "gavel", "bleat"};

    srand((unsigned)time(nullptr));
    string secret = words[rand() % words.size()];

    WordGame game(secret, 6);
    game.play();
}
