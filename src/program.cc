#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <assert.h>
#include <stdlib.h>
#include <algorithm>

using namespace std;

int n, p, maximum_possible_value;
vector<vector<int>> t;
vector<vector<int>> shortest_dist;
vector<vector<int>> maximum_dist;

int next_var = 1;

int LIT_TRUE;
int LIT_FALSE;

vector<vector<int>> var_X;
vector<vector<int>> var_C;
vector<int> C_vars;
vector<vector<vector<int>>> var_Eq;
vector<vector<vector<vector<int>>>> var_H;
vector<vector<int>> var_S;

vector<vector<int>> base_clauses;

void commit_clause(const vector<int>& lits) {
    vector<int> clean;
    for (int l : lits) {
        if (l == LIT_TRUE) return;
        if (l == -LIT_FALSE) return;
        if (l == LIT_FALSE) continue;
        if (l == -LIT_TRUE) continue;
        clean.push_back(l);
    }
    
    if (clean.empty()) {
        base_clauses.push_back({LIT_FALSE});
    } else {
        base_clauses.push_back(clean);
    }
}

int get_Eq(int s, int j, int d) {
    if (d < 0) return LIT_FALSE;
    if (s == j) return (d == 0) ? LIT_TRUE : LIT_FALSE;
    if (d < shortest_dist[s][j] || d > maximum_dist[s][j]) return LIT_FALSE;
    if (var_Eq[s][j][d] == 0) var_Eq[s][j][d] = next_var++;
    return var_Eq[s][j][d];
}

int get_H(int s, int j, int d, int i) {
    if (var_H[s][j][d][i] == 0) var_H[s][j][d][i] = next_var++;
    return var_H[s][j][d][i];
}

int get_S(int k, int v) {
    if (v == 0) return LIT_TRUE;
    if (k == 0) return LIT_FALSE;
    if (v > k) return LIT_FALSE;
    if (var_S[k][v] == 0) var_S[k][v] = next_var++;
    return var_S[k][v];
}

void calculate_floyd_warshall() {
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            int ik = shortest_dist[i][k];
            if (ik == -1) continue;
            for (int j = 0; j < n; ++j) {
                int ij = shortest_dist[i][j];
                int kj = shortest_dist[k][j];
                if (kj != -1) {
                    if (ij == -1 || ij > (ik + kj)) {
                        shortest_dist[i][j] = ik + kj;
                    }
                }
            }
        }
    }
}

void calculate_max_dist_time() {
    maximum_possible_value = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            int ij = shortest_dist[i][j];
            if (ij != -1) {
                int mij = ij + ((ij * p) / 100);
                maximum_dist[i][j] = mij;
                if (mij > maximum_possible_value) {
                    maximum_possible_value = mij;
                }
            }
        }
    }
}

int main() {
    if (!(cin >> n)) return 0;
    cout << n << endl;

    t.assign(n, vector<int>(n));
    shortest_dist.assign(n, vector<int>(n));
    maximum_dist.assign(n, vector<int>(n, -1));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> t[i][j];
            cout << t[i][j] << (j == n - 1 ? "" : " ");
        }
        cout << endl;
    }

    cin >> p;
    cout << p << endl;

    shortest_dist = t;
    calculate_floyd_warshall();
    calculate_max_dist_time();
    
    LIT_TRUE = next_var++;
    LIT_FALSE = next_var++;
    base_clauses.push_back({LIT_TRUE});
    base_clauses.push_back({-LIT_FALSE});

    var_X.assign(n, vector<int>(n, 0));
    var_C.assign(n, vector<int>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j && t[i][j] != -1) {
                var_X[i][j] = next_var++;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (t[i][j] != -1 && t[j][i] != -1) {
                var_C[i][j] = next_var++;
                C_vars.push_back(var_C[i][j]);
            }
        }
    }

    var_Eq.assign(n, vector<vector<int>>(n, vector<int>(maximum_possible_value + 1, 0)));
    var_H.assign(n, vector<vector<vector<int>>>(n, vector<vector<int>>(maximum_possible_value + 1, vector<int>(n, 0))));

    int W = C_vars.size();
    var_S.assign(W + 1, vector<int>(W + 1, 0));

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (t[i][j] == -1 && t[j][i] == -1) {
                continue;
            } else if (t[i][j] != -1 && t[j][i] == -1) {
                commit_clause({var_X[i][j]});
            } else if (t[i][j] == -1 && t[j][i] != -1) {
                commit_clause({var_X[j][i]});
            } else {
                commit_clause({var_X[i][j], var_X[j][i]});
                commit_clause({-var_C[i][j], -var_X[i][j], -var_X[j][i]});
                commit_clause({var_X[i][j], var_C[i][j]});
                commit_clause({var_X[j][i], var_C[i][j]});
            }
        }
    }

    for (int s = 0; s < n; ++s) {
        for (int j = 0; j < n; ++j) {
            if (s == j) continue;
            if (maximum_dist[s][j] == -1) continue;

            vector<int> reach_clause;
            for (int d = shortest_dist[s][j]; d <= maximum_dist[s][j]; ++d) {
                reach_clause.push_back(get_Eq(s, j, d));
            }
            commit_clause(reach_clause);

            for (int d = shortest_dist[s][j]; d <= maximum_dist[s][j]; ++d) {
                int eq_lit = get_Eq(s, j, d);
                if (eq_lit == LIT_FALSE || eq_lit == LIT_TRUE) continue;

                vector<int> implication;
                implication.push_back(-eq_lit);

                for (int i = 0; i < n; ++i) {
                    if (i == j) continue;
                    if (t[i][j] == -1) continue;
                    int prev_d = d - t[i][j];
                    if (prev_d < 0) continue;

                    int prev_eq = get_Eq(s, i, prev_d);
                    if (prev_eq == LIT_FALSE) continue;

                    int h_lit = get_H(s, j, d, i);
                    implication.push_back(h_lit);

                    commit_clause({-h_lit, var_X[i][j]});
                    commit_clause({-h_lit, prev_eq});
                }
                commit_clause(implication);
            }
        }
    }

    for (int k = 1; k <= W; ++k) {
        for (int v = 1; v <= k; ++v) {
            int s_cur = get_S(k, v);
            int s_prev = get_S(k - 1, v);
            int s_prev_v = get_S(k - 1, v - 1);
            int c_var = C_vars[k - 1];

            commit_clause({-s_prev, s_cur});
            commit_clause({-s_prev_v, -c_var, s_cur});
            commit_clause({-s_cur, s_prev, s_prev_v});
            commit_clause({-s_cur, s_prev, c_var});
        }
    }

    int low = 0, high = W, ans = 0;
    vector<int> best_q;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        
        ofstream cnf("tmp.rev");
        int clauses_count = base_clauses.size();
        
        if (mid > 0) {
            int target_s = get_S(W, mid);
            if (target_s != LIT_TRUE) {
                clauses_count++;
            }
        }
        
        for (const auto& c : base_clauses) {
            for (int l : c) cnf << l << " ";
            cnf << "0\n";
        }
        
        if (mid > 0) {
            int target_s = get_S(W, mid);
            if (target_s == LIT_FALSE) {
                cnf << target_s << " 0\n"; 
            } else if (target_s != LIT_TRUE) {
                cnf << target_s << " 0\n";
            }
        }
        
        cnf << "p cnf " << (next_var - 1) << " " << clauses_count << "\n";
        cnf.close();

        int status = system("tac tmp.rev | kissat --quiet | grep -E -v \"^c\" | tail --lines=+2 | cut --delimiter=' ' --field=1 --complement > tmp.out");
        if (status == -1) {
            cerr << "Warning: Failed to execute the SAT solver pipeline.\n";
        }
        
        ifstream sol("tmp.out");
        int lit;
        bool sat = false;
        vector<int> current_q;
        while (sol >> lit) {
            sat = true;
            current_q.push_back(lit);
        }
        sol.close();

        if (sat) {
            ans = mid;
            best_q = current_q;
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    vector<int> true_lits(next_var, 0);
    for (int lit : best_q) {
        if (lit > 0 && lit < next_var) true_lits[lit] = 1;
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i != j && t[i][j] != -1 && t[j][i] != -1) {
                if (true_lits[var_X[i][j]] && !true_lits[var_X[j][i]]) {
                    cout << i << " " << j << endl;
                }
            }
        }
    }
    cout << ans << endl;

    return 0;
}