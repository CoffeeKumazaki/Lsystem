#pragma once
#include <cstdint>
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

  static void set_seed(std::uint64_t seed);

  void print();

private:
  void parse_rule(std::string srule);
  // 出力が規格で定められた mt19937_64 を使い、同じ seed なら処理系に依らず同じ乱数列で規則を選ぶ.
  static std::mt19937_64& engine();

public:
  std::string pre;
  StocasticRules rules;
  double prob_tot = 0.0;
};

using Rules = std::map<std::string /* target */, Rule>;