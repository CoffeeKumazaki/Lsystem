#include <iostream>
#include <random>
#include <stdexcept>
#include <cmath>
#include <Rule.hpp>

using namespace std;

string removeSpace(string trg) {

  string ret;
  for (size_t i = 0; i < trg.size(); i++)
  {
    if (trg[i] != ' ') {
      ret += trg[i];
    }
  }

  return ret;
}

Rule::Rule() {
}

Rule::Rule(string srule) {

  srule = removeSpace(srule);
  auto pos = srule.find("=>");
  if (pos == -1){
    throw std::invalid_argument("Rule should include =>");
  }
  pre = srule.substr(0, pos);
  srule.erase(0, pos+2);

  while ((pos = srule.find(",")) != string::npos ) {
    string s = srule.substr(0, pos);
    parse_rule(s);
    srule.erase(0, pos + 1);
  }
  parse_rule(srule);

  if (!(prob_tot > 0.0) || !std::isfinite(prob_tot)) {
    throw std::invalid_argument("total probability must be positive and finite: " + pre);
  }
}

void Rule::parse_rule(string srule) {

  auto pos1 = srule.find("(");
  auto pos2 = srule.find(")");
  if (pos1 != -1 && pos2 != -1) {
    string r = srule.substr(0, pos1);
    string ps = srule.substr(pos1+1, pos2-pos1-1);
    float p = 0.0f;
    size_t consumed = 0;
    try {
      p = stof(ps, &consumed);
    } catch (const std::invalid_argument&) {
      throw std::invalid_argument("invalid probability: " + srule);
    } catch (const std::out_of_range&) {
      throw std::invalid_argument("probability out of range: " + srule);
    }
    if (consumed != ps.size() || !std::isfinite(p) || p < 0.0f) {
      throw std::invalid_argument("invalid probability: " + srule);
    }
    // cout << r << " " << p << endl;
    rules.push_back(StocasticRule(r, p));
    prob_tot += p;
  }
  else if (pos1 == -1 && pos2 == -1) {
    // cout << srule << endl;
    float p = (prob_tot > 0) ? max(0.0, 1.0 - prob_tot) : 1.0;
    rules.push_back(StocasticRule(srule, p));
    prob_tot += p;
  }
  else {
    throw std::invalid_argument("( or ) is missing: " + srule);
  }
}

mt19937_64& Rule::engine() {
  static mt19937_64 eng(random_device{}());
  return eng;
}

void Rule::set_seed(std::uint64_t seed) {
  engine().seed(seed);
}

string Rule::convert() {

  // [0, prob_tot) の一様乱数. std::uniform_real_distribution は実装依存なので使わない.
  const double u = static_cast<double>(engine()() >> 11) * (1.0 / 9007199254740992.0);
  double p = prob_tot * u;
  double ptot = 0.0;
  for (auto r : rules) {
    if (r.second + ptot >= p) {
      return r.first;
    }
    ptot += r.second;
  }

  throw std::runtime_error("failed to convert rule: " + pre);
}

void Rule::print() {
  cout << "--" << endl;
  cout << "  target : " + pre << endl;
  for (size_t i = 0; i < rules.size(); i++) {
    cout <<  ((i == 0) ? "  rule   : " : "           ") + rules[i].first 
         <<  " (" << rules[i].second << ")" << endl;
  }  
}