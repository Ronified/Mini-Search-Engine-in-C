#include "../include/utils.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

const char* STOP_WORDS[] = {
    "the", "is", "at", "which", "on", "and", "a", "an", "in", "to", "of", "for", "with", "as", "it", "by", "that", "this", "are", "be", "or", "from", "but", "not", "what", "all", "were", "when", "we", "there", "can", "an", "your", "which", "their", "said", "if", "do", "will", "each", "about", "how", "up", "out", "them", "then", "she", "many", "some", "so", "these", "would", "other", "into", "has", "more", "her", "two", "like", "him", "see", "time", "could", "no", "make", "than", "first", "been", "its", "who", "now", "people", "my", "made", "over", "down", "only", "way", "find", "use", "may", "water", "long", "little", "very", "after", "words", "called", "just", "where", "most", "know", "get", "through", "back", "much", "before", "go", "good", "new", "write", "our", "used", "me", "man", "too", "any", "day", "same", "right", "look", "think", "also", "around", "another", "came", "come", "work", "three", "word", "must", "because", "does", "part", "even", "place", "well", "such", "here", "take", "why", "thing", "help", "put", "years", "different", "away", "again", "off", "went", "old", "number", "great", "tell", "men", "say", "small", "every", "found", "still", "between", "name", "should", "mr", "home", "big", "give", "air", "line", "set", "own", "under", "read", "last", "never", "us", "left", "end", "along", "while", "might", "next", "sound", "below", "saw", "something", "thought", "both", "few", "those", "always", "show", "large", "often", "together", "asked", "house", "don", "world", "going", "want", "school", "important", "until", "form", "food", "keep", "children", "feet", "land", "side", "without", "boy", "once", "animal", "life", "enough", "took", "sometimes", "four", "head", "above", "kind", "began", "almost", "live", "page", "got", "earth", "need", "far", "hand", "high", "year", "mother", "light", "parts", "country", "father", "let", "night", "picture", "being", "study", "second", "eyes", "soon", "times", "story", "boys", "since", "white", "ever", "paper", "hard", "near", "sentence", "better", "best", "across", "during", "today", "however", "sure", "knew", "it's", "try", "told", "young", "sun", "thing", "whole", "hear", "example", "heard", "several", "change", "answer", "room", "sea", "against", "top", "turned", "learn", "point", "city", "play", "toward", "five", "himself", "usually", "money", "seen", "didn't", "car", "morning", "i'm", "body", "upon", "family", "later", "turn", "move", "face", "door", "cut", "done", "group", "true", "half", "red", "fish", "plants", "living", "black", "eat", "short", "united", "run", "book", "gave", "order", "open", "ground", "cold", "really", "table", "remember", "tree", "course", "front", "american", "space", "inside", "ago", "sad", "early", "learned", "brought", "close", "nothing", "though", "idea", "before", "lived", "became", "add", "become", "grow", "draw", "yet", "less", "wind", "behind", "cannot", "letter", "among", "able", "dog", "shown", "mean", "english", "rest", "perhaps", "certain", "six", "feel", "fire", "ready", "green", "yes", "built", "special", "ran", "full", "town", "complete", "oh", "person", "hot", "anything", "hold", "state", "list", "stood", "hundred", "ten", "fast", "felt", "kept", "notice", "can't", "strong", "voice", "probably", "area", "horse", "matter", "stand", "box", "start", "that's", "class", "piece", "surface", "river", "common", "stop", "am", "talk", "whether", "fine", "round", "dark", "past", "ball", "girl", "road", "blue", "instead", "either", "held", "already", "warm", "gone", "finally", "summer", "understand", "moon", "animals", "mind", "outside", "power", "problem", "longer", "winter", "deep", "heavy", "carefully", "follow", "beautiful", "everyone", "leave", "everything", "game", "system", "bring", "watch", "shell", "dry", "within", "floor", "ice", "ship", "themselves", "begin", "fact", "third", "quite", "carry", "distance", "although", "sat", "possible", "heart", "real", "simple", "snow", "rain", "suddenly", "easy", "leaves", "lay", "size", "wild", "weather", "miss", "pattern", "sky", "walked", "main", "someone", "center", "field", "stay", "itself", "boat", "question", "wide", "least", "tiny", "hour", "happened", "foot", "care", "low", "else", "gold", "build", "glass", "rock", "tall", "bottom", "check", "reading", "fall", "poor", "map", "friend", "language", "job", "music", "buy", "window", "mark", "heat", "grew", "listen", "ask", "single", "clear", "energy", "week", "explain", "lost", "spring", "travel", "wrote", "farm", "circle", "whose", "correct", "bed", "measure", "straight", "base", "mountain", "caught", "hair", "bird", "wood", "color", "war", "fly", "yourself", "seem", "thus", "square", "moment", "teacher", "happy", "bright", "sent", "present", "plan", "rather", "length", "speed", "machine", "information", "except", "figure", "you're", "free", "fell", "suppose", "natural", "ocean", "government", "baby", "grass", "plane", "street", "reasons", "difference", "maybe", "history", "mouth", "middle", "step", "child", "strange", "wish", "soil", "human", "trip", "woman", "eye", "milk", "choose", "north", "seven", "famous", "late", "pay", "sleep", "iron", "trouble", "store", "beside", "oil", "modern", "fun", "catch", "business", "reach", "lot", "won't", "case", "speak", "shape", "eight", "edge", "soft", "village", "object", "age", "minute", "wall", "meet", "record", "copy", "forest", "especially", "necessary", "he's", "unit", "flat", "direction", "south", "subject", "skin", "wasn't", "i've", "yellow", "party", "force", "test", "bad", "temperature", "pair", "ahead", "wrong", "practice", "sand", "tail", "wait", "difficult", "general", "cover", "material", "is", "are", NULL
};


void toLowerCase(char* str) {
    if (!str) return;
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void removePunctuation(char* str) {
    if (!str) return;
    int j = 0;
    for (int i = 0; str[i]; i++) {
        // Keep alphanumeric
        if (isalnum((unsigned char)str[i])) {
            str[j++] = str[i];
        } else if (str[i] == '-' || str[i] == '\'') {
            // Keep hyphens and apostrophes to avoid splitting "didn't" or "sub-zero" incorrectly if we want
            // but for simplicity, we'll strip them to handle them uniformly.
            // A strict remove punctuation keeps only isalnum.
        }
    }
    str[j] = '\0';
}

int isStopWord(const char* word) {
    if (!word || strlen(word) == 0) return 1;
    for (int i = 0; STOP_WORDS[i] != NULL; i++) {
        if (strcmp(word, STOP_WORDS[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void* safeMalloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

#ifdef _WIN32
// strdup is deprecated in MSVC, better to implement a cross-platform safeStrdup
char* safeStrdup(const char* s) {
    if (!s) return NULL;
    size_t len = strlen(s) + 1;
    char* copy = (char*)safeMalloc(len);
    memcpy(copy, s, len);
    return copy;
}
#else
char* safeStrdup(const char* s) {
    if (!s) return NULL;
    char* copy = strdup(s);
    if (!copy) {
        fprintf(stderr, "Error: String duplication failed.\n");
        exit(EXIT_FAILURE);
    }
    return copy;
}
#endif
