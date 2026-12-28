/*
 * ============================================================================
 *  ALGORITHM: String / Constants Cheat Sheet (case conversion, lookup tables)
 * ============================================================================
 *
 *  WHAT IT DOES
 *  ------------
 *  A collection of copy-paste snippets, NOT a compilable file (the statements
 *  are at file scope and assume a string s): lower-casing a string with
 *  transform + ::tolower, manual case conversion by adding / subtracting
 *  'a' - 'A', days per month of a non-leap year (0-indexed, January = 0),
 *  seven-segment display masks for digits 0-9 (segment order: top, top-left,
 *  top-right, middle, bottom-left, bottom-right, bottom) with need[d] = number
 *  of lit segments, base-36 digit alphabets (upper and lower), the QWERTY
 *  keyboard letter order, and the vowels.
 *
 *  CLASSICAL PROBLEMS
 *  ------------------
 *  - Implementation problems on dates (day of year, days between dates).
 *  - Seven-segment / matchstick problems: "largest number with k segments",
 *    "which digits can a broken display turn into" (Codeforces style).
 *  - Base conversion up to base 36 (ALPHA[d] gives the digit character).
 *  - Keyboard-shift ciphers, vowel/consonant counting, case-insensitive
 *    string comparison.
 *
 *  HOW TO PLAY AROUND WITH IT
 *  --------------------------
 *  - The two manual for loops (to lower / to upper) are ALTERNATIVES: paste
 *    only the one you need.
 *  - Those manual loops have no isalpha check: digits, spaces and punctuation
 *    get corrupted. Safer: tolower(c) / toupper(c), or c ^= 32 on letters only.
 *  - Leap year: February has 29 days when (y % 4 == 0 && y % 100 != 0) ||
 *    y % 400 == 0.
 *  - Digit d can be turned into digit e by only ADDING segments iff
 *    (mask[d] & mask[e]) == mask[d]; convert the strings to 7-bit ints once.
 *  - Reverse lookup for base conversion: value = ALPHA.find(toupper(c)).
 *  - Keyboard neighbours: position of c is keyboard.find(c); the row breaks
 *    are after index 9 ("p") and index 18 ("l").
 *
 * ============================================================================
 */

transform(s.begin() , s.end() , s.begin() , ::tolower);
// manual versions (use ONE of the two loops; s must contain letters only)
for(auto &c : s){
    if(c < 'a') c += 'a' - 'A'; // to lower
}
for(auto &c : s){
    if(c >= 'a') c -= 'a' - 'A'; // to upper
}

vector<int> monthDays = {31 , 28 , 31 , 30 , 31 , 30 , 31 , 31 , 30 , 31 , 30 , 31};

// electronic boards length = 7
vector<string> digits = {"1110111", "0010010", "1011101", "1011011", "0111010", "1101011", "1101111", "1010010", "1111111", "1111011"};
vector<int> need = {6 , 2 , 5 , 5 , 4 , 5 , 6 , 3 , 7 , 6};

string ALPHA="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
string alpha="0123456789abcdefghijklmnopqrstuvwxyz";

string keyboard="qwertyuiopasdfghjklzxcvbnm";
string vowels="aeiou";
