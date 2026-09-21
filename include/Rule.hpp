#pragma once
#include <string>
#include <vector>
#include <map>
#include <random>

using StocasticRule = std::pair<std::string /* rule */, float/* probability */>;
using StocasticRules = std::vector<StocasticRule>;

class Rule {

public:
  Rule();
  Rule(std::string srule);
  std::string convert();

  static void set_seed(unsigned int seed);

  void print();

private:
  void parse_rule(std::string srule);
  static std::default_random_engine& engine();

public:
  std::string pre;
  StocasticRules rules;
  double prob_tot = 0.0;
};

using Rules = std::map<std::string /* target */, Rule>;