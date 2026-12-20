#include <iostream>
#include <map>

class State {
public:
    State(std::string identifier, std::map<char,std::string> transitions,bool accepting);

    std::string identifier;
    std::map<char,std::string> transitions;
    bool accepting;
};

State::State(std::string identifier, std::map<char,std::string> transitions,bool accepting){
    this->identifier = identifier;
    this->transitions = transitions;
    this->accepting = accepting;
};

class node {
public:

    node(State * contents){this->contents = contents;};

    State * contents;
    node * nextNode = nullptr;
};

node* head = nullptr;
node* current = nullptr;

void addNewState(std::string identifier, std::map<char,std::string> transitions, bool accepting, std::string* language){


    node* iter = head;
    while(iter != nullptr){
        if (iter->contents->identifier == identifier) throw std::invalid_argument("Not a new state");
        iter = iter->nextNode;
    };




    State* newState = new State(identifier,transitions,accepting);
    if(head == nullptr){
        head = new node(newState);
        current = head;
    }else{
        current->nextNode = new node(newState);
        current = current->nextNode;
    }
};

class DFA {
public:

    DFA(std::string language, int charactersNum, std::string startState);
    ~DFA();

    node* head = nullptr;
    node* current = nullptr;
    std::string startState;
    std::string language;
    int charactersNum;
    void addNewState(std::string identifier, std::map<char,std::string> transitions, bool accepting);
    void printIDs();
    bool assessString(std::string input);
    node* getNode(std::string identifier);

    
};

DFA::DFA(std::string language, int charachterNum, std::string startState){
    this->language = language;
    this->charactersNum = charachterNum;
    this->startState = startState;
};

DFA::~DFA(){
    node* iter = head;
    node* prev = iter;
    while(iter != nullptr){
        iter = iter->nextNode;
        delete prev;
        prev = iter;
    };
    delete prev;
}

void DFA::addNewState(std::string identifier, std::map<char,std::string> transitions, bool accepting){


    node* iter = head;
    while(iter != nullptr){
        if (iter->contents->identifier == identifier) throw std::invalid_argument("Not a new state");
        iter = iter->nextNode;
    };

    bool allPresent = false;

    for(int i = 0; i < this->charactersNum; i++){
        allPresent = false;
        for(std::map<char,std::string>::iterator j = transitions.begin(); j != transitions.end();j++){
            if(j->first == language[i]){
                allPresent = true;
                break;
            };
        };
        std::string e_msg = "Transitions don't cover the language for " + identifier;
        if(not allPresent) throw std::invalid_argument(e_msg);

    };

    State* newState = new State(identifier,transitions,accepting);
    if(head == nullptr){
        head = new node(newState);
        current = head;
    }else{
        current->nextNode = new node(newState);
        current = current->nextNode;
    }
};

void DFA::printIDs(){
    node* iter = this->head;
    while(iter != nullptr){
        std::cout << (*iter->contents).identifier << std::endl;
        iter = iter->nextNode;
    };
};

node* DFA::getNode(std::string identifier){
    node* iter = this->head;
    while(iter != nullptr){
        if(iter->contents->identifier == identifier) return iter;
        iter = iter->nextNode;
    };
    return iter;
};

bool DFA::assessString(std::string input){
    try{
        std::string curr = this->startState;
        std::map<char, std::string> transitions;
        for(int i = 0; i<input.size();i++){
            transitions = getNode(curr)->contents->transitions;
            curr = transitions[input[i]];
        };

        return getNode(curr)->contents->accepting;

    } catch(std::exception()){
        std::cout << "Something broke" << std::endl;
        return false;
    }
};

int main(){

    std::string lang = "ab";
    DFA M(lang,2,"q1");

    M.addNewState("q1",{{'a',"q1"},{'b',"q2"}},false);
    M.addNewState("q2",{{'a',"q2"},{'b',"q3"}},false);
    M.addNewState("q3",{{'a',"q3"},{'b',"q3"}},true);

    std::string inputSequence;
    std::cout << "Enter the input sequence: ";
    std::cin >> inputSequence;
    bool accepted = M.assessString(inputSequence);
    std::cout << "The message was" << (accepted ? " ": " not ") << "accepted"<< std::endl;

    return 0;

};