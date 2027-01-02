class Solution {
public:
    int primes[4] = {2,3,5,7}, countpexpt[4];
    bool used[10];
    vector<pair<int,int>> pfactors[10] = {
        {},{},{{0,1}},{{1,1}},{{0,2}},{{2,1}},
        {{0,1},{1,1}},{{3,1}},{{0,3}},{{1,2}}
    };
    int memo[47][4]; string mmstr[47]; int indexes[47], p = 0;
    string create(){
        string str = "";
        int temp[4] = {countpexpt[0],countpexpt[1],countpexpt[2],countpexpt[3]};
        for(int digit = 9; digit >= 2; digit--){
            int l = -1;
            for(int j = 0; j < pfactors[digit].size(); j++){
                int v = floor((float)(temp[pfactors[digit][j].first] / pfactors[digit][j].second));
                if(l == -1) l = v;
                else l = min(l,v);
            }
            if(l > 0){
                for(int j = 0; j < pfactors[digit].size(); j++)
                    temp[pfactors[digit][j].first] -= l * pfactors[digit][j].second;
                for(int k = 0; k < l; k++) 
                    str = to_string(digit) + str;
            }
        }
        return str;
    }
    string smallestNumber(string& num, long long& t){
        for(int i = 0; i < 4; i++)
            while(t % primes[i] == 0){
                countpexpt[i] += 1;
                t /= primes[i];
            }
        if(t != 1) return "-1";
        int n = num.length();
        string total = create(); 
        if(total.length() > n) return total;

        string v = total;

        indexes[p] = -1;
        for(int j = 0; j < 4; j++) memo[p][j] = countpexpt[j];
        mmstr[p++] = v;

        int i = 0;
        for(i; i < num.length(); i++){
            if(!used[num[i] - '0']){
                bool change = false;
                for(int j = 0; j < pfactors[num[i] - '0'].size(); j++){
                    int id = pfactors[num[i] - '0'][j].first,
                        remv = pfactors[num[i] - '0'][j].second,
                        tmp = countpexpt[id];
                    countpexpt[id] = max(0, countpexpt[id] - remv);
                    if(countpexpt[id] != tmp) change = true;
                }
                if(change){
                    v = create();
                    indexes[p] = i;
                    for(int j = 0; j < 4; j++) memo[p][j] = countpexpt[j];
                    mmstr[p++] = v;
                }
                else used[num[i] - '0'] = true;
            }
            if((i + 1) + v.length() > num.length()) break;
            else if(num[i] == '0'){
                for(int k = num.length() - v.length() - 1; k >= i; k--) 
                    num[k] = '1';
                for(int k = num.length() - v.length(); k < num.length(); k++)
                    num[k] = v[k - (num.length() - v.length())];
                return num;
            }
        }
        p--;
        if(i == num.length()) return num;

        for(i; i >= 0; i--){
            if(i == indexes[p]) p--;
            for(int digit = (num[i] - '0') + 1; digit <= 9; digit++){
                v = mmstr[p]; for(int j = 0; j < 4; j++) countpexpt[j] = memo[p][j];
                num[i] = (digit + '0');
                bool change = false;
                for(int j = 0; j < pfactors[digit].size(); j++){
                    int id = pfactors[digit][j].first,
                        remv = pfactors[digit][j].second,
                        tmp = countpexpt[id];
                    countpexpt[id] = max(0,countpexpt[id] - remv);
                    if(countpexpt[id] != tmp) change = true;
                }
                if(change) v = create();
                if((i + 1) + v.length() <= num.length()){
                    for(int k = num.length() - v.length(); k < num.length(); k++)
                        num[k] = v[k - (num.length() - v.length())];
                    return num;
                }
            }
            num[i] = '1';
        }

        for(int k = num.length() - total.length(); k < num.length(); k++)
            num[k] = total[k - (num.length() - total.length())];
        num = "1" + num;
        return num;
    }
};