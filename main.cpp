#include <bits/stdc++.h>
using namespace std;

struct instruction{
    int operands;
    int type;
    string opcode;
};

/// to create a map when i find the instruction i can translate it
map<string,instruction> ISA;
void generateISA()
{
    ISA["START"]={1,0,""};
    ISA["END"]={1,0,""};
    ISA["BASE"]={1,0,""};
    ISA["BYTE"]={1,5,""};
    ISA["WORD"]={1,5,""};
    ISA["RESB"]={1,0,""};
    ISA["RESW"]={1,0,""};
    freopen("ISA.txt","r",stdin);
    for(int k=0; k<59; k++){
    string temp;
    getline(cin,temp);
    string inst="";
    int i=0;
    while(temp[i]!=' ') inst+=temp[i++];
    i++;
    int operands=-1;
    string type="";
    while(!all_of(type.begin(), type.end(), [](unsigned char c) {
        return isdigit(c);}) || type=="")
        {
        type="";
    while(temp[i]!=' ' && temp[i]!=',') type+=temp[i++];
    i++;
    operands++;
        }

    int intType;
    try {
    intType=stoi(type);
    }
     catch (const invalid_argument& e) {
        cout << "Invalid argument error caught: " << e.what() << "\n";
        cout << "The string '" << type << "' is not a number!\n";
    }
    string opcode="";
    opcode+=temp[i];
    opcode+=temp[i+1];
    // cout<<inst<<' '<<operands<<' '<<type<<' '<<opcode<<endl;
    struct instruction o={operands,intType,opcode};
    ISA[inst]=o;
    if (intType==3)
    {
    struct instruction p={operands,intType+1,opcode};
    ISA["+"+inst]=p;
    }
}
cin.clear();
return;
}

/// to convert input txt to data
vector<vector<string>> input;
//label instruction operands
void parseInput(){
    freopen("inSICXE.txt","r",stdin);
    string temp;
    while(getline(cin,temp))
    {
        // cout<<"La: "<<temp<<endl;
        vector<string> cur;
        string inst="";
        int i=0;
        while(temp[i]=='\t' || temp[i]==' ') i++;
        while(temp[i]!='\t' && i<temp.size()) inst+=temp[i++];
        i++;
        if (!ISA.count(inst))
        {
            //da label
            cur.push_back(inst);
            inst="";
            while(temp[i]=='\t' || temp[i]==' ') i++;
            while(temp[i]!='\t' && i<temp.size()) inst+=temp[i++];
            i++; 
        }
        cur.push_back(inst);
        int operands=ISA[inst].operands;
        for(int j=0; j<operands;j++)
        {
            string operand="";
            while(temp[i]!='\n' && temp[i]!='\t' && temp[i]!=' ' && temp[i]!=',' && i<temp.size()) operand+=temp[i++];
            i++;
            cur.push_back(operand);
        }
        input.push_back(cur);
        // for(auto x:cur) cout<<x<<' ';
        // cout<<endl;
    }
}
map<string,int> SymbolTable;
vector<int> locationCounter;
string BASE="";
void pass1()
{
    int pc=stoi(input[0][2]);
    SymbolTable[input[0][0]]=pc;
    for(int k=0; k<input.size(); k++)
    {
        // cout<<pc<<' '<<cur[0]<<endl;
        vector<string> cur=input[k];
        string label="";
        string inst=cur[0];
        if (!ISA.count(cur[0])){
            //then it is a label
            label=inst;
            inst=cur[1];
        }
        if (label!="")
        {
            SymbolTable[label]=pc;
        }
        locationCounter.push_back(pc);
        // input[k].push_back(to_string(pc));
        if (inst=="RESB"){
            pc+=stoi(cur[cur.size()-1]);
        }
        else if (inst=="RESW"){
            pc+=3*stoi(cur[cur.size()-1]);
        }
        else if (inst=="BYTE"){
            string address=cur[cur.size()-1];
            if (address[0]=='C'){
                pc+=(address.size()-3);
            }
            else
            {
                pc+=((address.size()-3)/2)+((address.size()-3)%2); 
            }
        }
        else if (inst=="WORD")
        {
            pc+=3;
        }
        else if (inst=="BASE")
        {
            BASE=cur[cur.size()-1];
        }
        else
        pc+=ISA[inst].type;
    }
}
vector<vector<string>> table;
//Location Counter, labels, instructions, references, and object code
string toHex(int num) {
    if (num == 0) return "0";
    const char hexDigits[] = "0123456789abcdef";
    string result = "";
    int n = num; 
    while (n > 0) {
        int remainder = n % 16;
        result += hexDigits[remainder];
        n /= 16;
    }
    reverse(result.begin(), result.end());
    return result;
}
string hexToBits(string hexStr, int n) {
    string bits = "";
    
    for (int i = 0; i < n; ++i) {
        char c = hexStr[i];
        int val = 0;
        
        if (c >= '0' && c <= '9') val = c - '0';
        else if (c >= 'a' && c <= 'f') val = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') val = c - 'A' + 10;
        
        bits += (val & 8) ? '1' : '0';
        bits += (val & 4) ? '1' : '0';
        bits += (val & 2) ? '1' : '0';
        bits += (val & 1) ? '1' : '0';
    }
    
    return bits;
}
string bitsToHex(string bits) {
    if (bits.empty()) return "0";
    
    while (bits.length() % 4 != 0) {
        bits = "0" + bits;
    }
    
    const char hexDigits[] = "0123456789ABCDEF";
    string hexStr = "";
    
    for (size_t i = 0; i < bits.length(); i += 4) {
        int chunkVal = 0;
        for (int j = 0; j < 4; ++j) {
            chunkVal <<= 1;
            if (bits[i + j] == '1') {
                chunkVal |= 1;
            }
        }
        hexStr += hexDigits[chunkVal];
    }
    
    return hexStr;
}
map<string, string> REG_HEX_VALUES = {
    {"A",  "0"},
    {"X",  "1"},
    {"L",  "2"},
    {"B",  "3"},
    {"S",  "4"},
    {"T",  "5"},
    {"F",  "6"},
    {"PC", "8"},
    {"SW", "9"}
};
string padHex(string hex, int length) {
    while (hex.length() < length) {
        hex = "0" + hex;
    }
    return hex;
}
void pass2(){
    for(int k=0; k<input.size(); k++) 
    {
        // cout<<"IN "<<k<<endl;
        vector<string> cur=input[k];//label inst operand
    //     if (k==33){
    //     cout<<cur[0]<<endl;
    //     // cout<<cur[1]<<endl;
    //     // cout<<cur[2]<<endl;
    // }
        string inst=cur[0];
        string label="";
        string ref="";
        // if (k==33){
        // cout<<cur[0]<<endl;
        // cout<<inst<<' '<<label<<' '<<ref<<endl;
        // cout<<ISA.count(inst)<<' '<<ISA[inst].type<<endl;
        // }
        if (!ISA.count(inst))
        {
            label=inst;
            inst=cur[1];
            ref="";
        }
        string objectCode="";
        // cout<<"OKAY?"<<endl;
        if(ISA[inst].type==0)
        {
            objectCode="------";
        }
        else if (ISA[inst].type==5)
        {
              if (inst==cur[0])ref=cur[1];
            else ref=cur[2];
            if (inst == "BYTE") { 
                if (ref[0] == 'C' || ref[0] == 'c') {
                    string content = ref.substr(2, ref.size() - 3);
                    for (char c : content) { 
                        objectCode += padHex(bitsToHex(hexToBits(toHex((int)c),1)),2);
                    } 
                } else if (ref[0] == 'X' || ref[0] == 'x') { 
                    objectCode = ref.substr(2, ref.size() - 3); 
                }
            } else if (inst == "WORD") { 
                int val = stoi(ref); 
                objectCode = padHex(toHex(val), 6); 
            } else { 
                objectCode = ""; 
            }
        }
        else if (ISA[inst].type==1)
        {
            objectCode = ISA[inst].opcode;
        }
        else if (ISA[inst].type==2)
        {
            string r1="A", r2="A";
            if ((inst==cur[0] && cur.size()==3) || (inst==cur[1] && cur.size()==4))
            {
                r1=cur[cur.size()-2];
                r2=cur[cur.size()-1];
            }
            else r1=cur[cur.size()-1];
            objectCode = ISA[inst].opcode + REG_HEX_VALUES[r1] + REG_HEX_VALUES[r2];
        }
        else
        {
            //3 or 4
            //nixbpe
            if (inst=="RSUB") {objectCode=ISA[inst].opcode+"0000";}
            else{
            if (inst==cur[0])ref=cur[1];
            else ref=cur[2];
            string uneditedref=ref;
            string flags="000000";
            string opcode=hexToBits(ISA[inst].opcode,2);
            if (ref[0]=='@')
            {
                flags[0]='1';
                ref=ref.substr(1,ref.size()-1);
            }
            else if (ref[0]=='#')
            {
                flags[1]='1';
                ref=ref.substr(1,ref.size()-1);
            }
            else
            {
                flags[0]='1';
                flags[1]='1';
            }
            
            if (ref[ref.size()-1]=='X' && ref[ref.size()-2]==',') {
                flags[2]='1';
                ref=ref.substr(0,ref.size()-2);
            }
            // cout<<"HENA TAMAM"<<endl;
            int address;
            if (ISA[inst].type==4){ flags[5]='1'; address=SymbolTable[ref];}
            else if (flags[0]=='0' && flags[1]=='1')
            {
                //immediate
                if (!ref.empty() && all_of(ref.begin(), ref.end(), ::isdigit)) {
                address=stoi(ref);
                }
                else address=SymbolTable[ref];
            }
            else if (flags[1]=='0' && flags[0]=='1')
            {
                //indirect
                int firstaddress=SymbolTable[ref];
                auto it = find(locationCounter.begin(), locationCounter.end(), firstaddress);
                int index = distance(locationCounter.begin(), it);
                string y=input[index][input[index].size()-1];
                int targetAddress = SymbolTable[y];
                int pcVal = locationCounter[k+1];
                int disp = targetAddress - pcVal;
                //fyha comma x?
                if (disp >= -2048 && disp >= -2048 && disp <= 2047) { 
                    flags[4] = '1'; 
                    address = disp & 0xFFF; 
                } else {
                    disp = targetAddress - SymbolTable[BASE];
                    flags[3] = '1'; 
                    address = disp & 0xFFF; 
                } 
            }
            else
            {
                //pc or base
                //calculate address
                // cout<<ref<<endl;
                int targetAddress = SymbolTable[ref];
                int pcVal = locationCounter[k+1];
                int disp = targetAddress - pcVal;
                //fyha comma x?
                if (disp >= -2048 && disp >= -2048 && disp <= 2047) { 
                    flags[4] = '1'; 
                    address = disp & 0xFFF; 
                } else {
                    disp = targetAddress - SymbolTable[BASE];
                    flags[3] = '1'; 
                    address = disp & 0xFFF; 
                } 
            }
            opcode.pop_back();
            opcode.pop_back();
            opcode+=flags[0];
            opcode+=flags[1];
            flags=flags.substr(2,4);
            string w=padHex(toHex(address),3);
            if (ISA[inst].type==4) w=padHex(w,5);
            objectCode=bitsToHex(opcode)+bitsToHex(flags)+w;
            ref=uneditedref;
        }
    }

        table.push_back({toHex(locationCounter[k]),label,inst,ref,objectCode});
        // cout<<k<<' '<<pass2<<endl;
    }
}
void showTable()
{
    size_t maxLoc = 8, maxLabel = 8, maxInst = 8, maxRef = 8, maxObj = 12;
    for (const auto& row : table) {
        maxLoc   = max(maxLoc,   row[0].length());
        maxLabel = max(maxLabel, row[1].length());
        maxInst  = max(maxInst,  row[2].length());
        maxRef   = max(maxRef,   row[3].length());
        maxObj   = max(maxObj,   row[4].length());
    }

    maxLoc += 2; maxLabel += 2; maxInst += 2; maxRef += 2; maxObj += 2;
    string separator = "+" + string(maxLoc, '-') + "+" + string(maxLabel, '-') + "+" 
                     + string(maxInst, '-') + "+" + string(maxRef, '-') + "+" + string(maxObj, '-') + "+";
    
    cout << separator << endl;

    cout << "| " << left << setw(maxLoc - 1) << "LOC"
         << "| " << setw(maxLabel - 1) << "LABEL"
         << "| " << setw(maxInst - 1)  << "OPCODE"
         << "| " << setw(maxRef - 1)   << "OPERAND"
         << "| " << setw(maxObj - 1)   << "OBJ CODE" << "|" << endl;

    cout << separator << endl;

    for (const auto& row : table) {
        cout << "| " << left << setw(maxLoc - 1) << row[0]
             << "| " << setw(maxLabel - 1) << row[1]
             << "| " << setw(maxInst - 1)  << row[2]
             << "| " << setw(maxRef - 1)   << row[3]
             << "| " << setw(maxObj - 1)   << row[4] << "|" << endl;
    }

    cout << separator << endl;
}
int hexToDec(string hexString) {
    if (hexString.empty()) return 0;
    return static_cast<int>(stoul(hexString, nullptr, 16));
}
void generateHTERecord() {
    string programName=table[0][1];
    string startAddress=toHex(locationCounter[0]);
    string totalProgramLength=toHex(locationCounter[locationCounter.size()-1]-locationCounter[0]);
    while (programName.length() < 6) programName += " ";
    if (programName.length() > 6) programName = programName.substr(0, 6);
    string hStart = padHex(startAddress, 6);
    string hLength = padHex(totalProgramLength, 6);
    cout << "H^" << programName << "^" << hStart << "^" << hLength << endl;
    vector<string> mRecords;
    string currentTRecord = "";
    string tStartAddr = "";
    int currentTLengthBytes = 0;
    for (size_t i = 0; i < table.size(); ++i) {
        string loc = table[i][0];
        string inst = table[i][2];
        string objCode = table[i][4];
        
        if (inst == "RESB" || inst == "RESW") {
            if (!currentTRecord.empty()) {
                string lenHex = padHex(toHex(currentTLengthBytes), 2);
                cout << "T^" << padHex(tStartAddr, 6) << "^" << lenHex << currentTRecord << endl;
                currentTRecord = "";
                currentTLengthBytes = 0;
            }
            continue;
        }
    if (objCode.empty() || objCode=="------") {
            continue;
        }
        if (currentTRecord.empty()) {
            tStartAddr = loc;
        }
        int objBytes = objCode.length() / 2;
        if (currentTLengthBytes + objBytes > 30) {
            string lenHex = padHex(toHex(currentTLengthBytes), 2);
            cout << "T^" << padHex(tStartAddr, 6) << "^" << lenHex << currentTRecord << endl;
            
            // Start record gdyd
            tStartAddr = loc;
            currentTRecord = "^" + objCode;
            currentTLengthBytes = objBytes;
        } else {
            currentTRecord += "^" + objCode;
            currentTLengthBytes += objBytes;
        }

        if (!inst.empty() && inst[0] == '+') {
            int mAddrInt = hexToDec(loc) + 1; 
            string mAddrHex = padHex(toHex(mAddrInt), 6);
                        mRecords.push_back("M^" + mAddrHex + "^05");
        }
    }

    if (!currentTRecord.empty()) {
        string lenHex = padHex(toHex(currentTLengthBytes), 2);
        cout << "T^" << padHex(tStartAddr, 6) << "^" << lenHex << currentTRecord << endl;
    }

    for (const string& mRec : mRecords) {
        cout << mRec << endl;
    }
    cout << "E^" << hStart << endl;
}
int main()
{
    generateISA();
    parseInput();
    pass1();
    pass2();
    // cout<<"3odna b salam"<<endl;
    cout<<"========================================================OUTPUT TABLE============================================================\n";
    showTable();
    cout<<"=========================================================HTE RECORD============================================================\n";
    generateHTERecord();
    return 0;
}
