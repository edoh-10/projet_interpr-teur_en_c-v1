#include <iostream>
#include <string>
#include <vector>

// enum pour les différentes types du token
enum class TokenType{
    Number,
    Plus,
    Minus,
    Star,
    Slash,
    Identifier,
    End
};

// struct pour les types token
struct Token{
    TokenType type;
    int value;
    std::string text;
};

// vector pour contenir les mots clés pour le lexer
std::vector<std::string> mot_cle = {
    "if",
    "else",
    "while",
    "for",
    "return",
    "let",
    "var",
    "const",
    "function",
    "print",
    "true",
    "false",
    "null",
    "and",
    "or",
    "not",
    "break",
    "continue",
    "class",
    "new"
};

// fonction pour vérifier un entier
bool isADigit(char c){
    if(c >= '0' && c <= '9'){
        return true;
    }else{
        return false;
    }
}

// fonction pour vérifier un alpha
bool isAlpha(char c){
    if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'){
        return true;
    }else{
        return false; 
    }
}

// fonction pour vérifier un alpha numérique
bool isAlphaNum(char c){
    if(isAlpha(c) || isADigit(c)){
        return true;
    }else{
        return false;
    }
}

// class Lexer
class Lexer{
    private:
        std::string source;
        size_t i;

        char selecteur();
        char avanceur();
    public:
        Lexer(std::string src);
        std::vector<Token> Tokenizer();
};

Lexer::Lexer(std::string src){
    this->source = src;
    this->i = 0;
}

char Lexer::selecteur(){
    if(i >= source.size()) return '\0';
    return source[i];
}

char Lexer::avanceur(){
    char c = selecteur();
    i++;
    return c;
}

// méthode Tokenizer
std::vector<Token> Lexer::Tokenizer(){
    std::vector<Token> tokens;

    while(selecteur() != '\0'){
        char c = selecteur();

        if(c == ' '){
            avanceur();
        }else if(isADigit(c)){
            int value = 0;
            while (isADigit(selecteur())){
                value = value * 10 + (avanceur() - '0'); 
            }
            tokens.push_back({TokenType::Number, value, ""}); 
        }else if(isAlpha(c)){
            std::string text = "";
            while (isAlphaNum(selecteur())){
                text += avanceur();
            }
            tokens.push_back({TokenType::Identifier, 0, text});  
        }else if(c == '+'){
            tokens.push_back({TokenType::Plus, 0, ""});
            avanceur();
        }else if(c == '-'){
            tokens.push_back({TokenType::Minus, 0, ""});
            avanceur();
        }else if(c == '/'){
            tokens.push_back({TokenType::Slash, 0, ""});
            avanceur();
        }else if(c == '*'){
            tokens.push_back({TokenType::Star, 0, ""});
            avanceur();
        }
    }

    tokens.push_back({TokenType::End, 0, ""});
    return tokens;
}

// fonction pour récupérer le nom des tokens
std::string getNomToken(TokenType t){
    switch(t){
        case TokenType::Number: return "Number";
        case TokenType::Plus: return "Plus";
        case TokenType::Minus: return "Minus";
        case TokenType::Slash: return "Slash";
        case TokenType::Star: return "Star";
        case TokenType::Identifier: return "Identifier";
        case TokenType::End: return "EOF";
    }

    return "Unknown";
}

// fonction principale
int main(){
    std::string src_input;
    std::cout << "Entrez une source: ";
    std::getline(std::cin, src_input);

    // création de l'objet L1;
    Lexer L1(src_input);
    std::cout << "\n\n";

    std::vector<Token> tokens = L1.Tokenizer();

    std::cout << "Les tokens de la source sont:\n\n";

    for(Token t : tokens){
        if(t.type == TokenType::Number){
            std::cout << getNomToken(t.type) << "(" << t.value << ")";
        }else if(t.type == TokenType::Identifier){
            bool estMotCle = false;
            for(const std::string& s : mot_cle){
                if(t.text == s){
                    estMotCle = true;
                    break;
                }
            }

            if(estMotCle){
                std::cout <<  t.text;
            }else{
                std::cout << getNomToken(t.type) << "(" << t.text << ")";
            }
        }else{
            std::cout << getNomToken(t.type);
        }
        std::cout << "\n";
    }
}