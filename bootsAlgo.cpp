#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
#define pf push_front
#define ff first
#define ss second
#define fast_io ios_base::sync_with_stdio(NULL);cin.tie(NULL)
#define endl "\n"
#define test ll t; cin >> t; while(t--)
#define fauto(x) for(auto i : x)
#define vi vector<ll>
#define show(x) for(auto i : x) cout << i << " ";
#define inp(x) for(auto &i : x) cin >> i;

deque<ll>bq;
deque<ll>bm;

void two_com (deque<ll>& a) {
    ll size_a = a.size() - 1;
    ll carry = 0;
    ll add = 1;
    for (ll i = size_a; i >= 0; i--) {
        if(add) {
            if(a[i] + add == 2) {
                carry = 1;
                a[i] = 0;
            }
            else {
                a[i] = 1;
                break;
            }
            add = 0;
        }
        else{
            if(carry == 0) break;
            else if(a[i] + carry == 2) {
                a[i] = 0;
                carry = 1;
            }
            else{
                a[i] = 1;
                break;
            }
        }
    }
}

void sum (deque<ll>& a, deque<ll>& m) {
    ll carry = 0;
    for (ll i = 3; i >= 0; i--) {
        if (a[i] + m[i] + carry == 1) {
            a[i] = 1;
            carry = 0;
        }
        else if (a[i] + m[i] + carry == 2) {
            carry = 1;
            a[i] = 0;
        }
        else if (a[i] + m[i] + carry == 3) {
            carry = 1;
            a[i] = 1;
        }
    }
}

void solve() {
    // taking multiplicand and the multiplier ------>

    ll m, q; cin >> m >> q;

    ll sign_q = 0, sign_m = 0;

    // q , m are negative or positive ?

    if(q < 0) { sign_q = 1; q*= -1; }
    if(m < 0) { sign_m = 1; m*= -1; }

    // binary conversion :

    while (q != 0) {
        bq.pf(q % 2);
        q = q/2;
    }
    while (m != 0) {
        bm.pf(m % 2);
        m = m/2;
    }

    // adding sign bit

    bq.pf(0);
    bm.pf(0);

    //-------------------------------- 2's comp ---------------------------->

    deque<ll> com_q = bq;
    deque<ll> com_m = bm;

    for(auto &i : com_q){        // toggle - 1's comp
        if(i) i = 0;
        else i = 1;
    }
    for(auto &i : com_m){         // toggle - 1's comp
        if(i) i = 0;
        else i = 1;
    }

    two_com(com_q);
    two_com(com_m);

    if (sign_m) swap(com_m, bm);
    if (sign_q) swap(com_q, bq);

    //------------------------------ Two's Complement Done -----------------------

    deque<ll> acumo_q;
    // acumolator 0000
    acumo_q.pb(0);
    acumo_q.pb(0);
    acumo_q.pb(0);
    acumo_q.pb(0);

    // q - multiplyer
    
    fauto(bq) 
        acumo_q.pb(i);
    
    // q-1 
    acumo_q.pb(0);


    // fauto(acumo_q) cout << i << " ";
    // cout << endl;

    // ------------------------ Boots Algo ----------------------------

    ll counter = max(bq.size(), bm.size());
    ll aqSize = acumo_q.size();

    while (counter) {

        if(acumo_q[aqSize-1] == 1 && acumo_q[aqSize-2] == 0) {  // 01 -> a+m
                sum(acumo_q, bm);
        }
        else if(acumo_q[aqSize-1] == 0 && acumo_q[aqSize-2] == 1) { // 10 -> a+(-m)
                sum(acumo_q, com_m);
        }

        // right shift ----------------

        acumo_q.pop_back();
        acumo_q.pf(acumo_q[0]);

        counter--;
    }
    // removing q-1 from acumo_q
    acumo_q.pop_back();

    show(acumo_q);

    // ---------- 2's comp to decimal --------------

    ll decimal = 0;
    ll lastInd = acumo_q.size() - 1;
    for(ll i = lastInd; i >= 0; i--) {
        if(i != 0)
            decimal += acumo_q[i] * pow(2, lastInd-i);
        else
            decimal -= acumo_q[i] * pow(2, lastInd-i);
    }
    cout << endl << decimal;

}

int main(){
    fast_io;
    solve();
}
