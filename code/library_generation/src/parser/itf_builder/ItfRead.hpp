#pragma once

#include <memory>
#include <string>

#include "ItfService.hpp"
#include "itfrReader.hpp"

namespace ircx {

using namespace itf;

// interface between itf and ircx
class ItfRead {
 public:
  // Constructor
  ItfRead() = default;
  explicit ItfRead(const std::shared_ptr<ItfService>&);

  // Getter
  std::shared_ptr<ItfService> get_service() { return _itf_service; }
  std::shared_ptr<IrcProcessCorner> get_process_corner() { return _process_corner; }

  // Function
  bool createDb(const std::string&);

 private:
  // Callback
  static int technologyCb(itfCallBackType, const char*, itfiUserData);
  static int globalTemperatureCb(itfCallBackType, double, itfiUserData);
  static int backgroundErCb(itfCallBackType, double, itfiUserData);
  static int halfNodeScaleFactorCb(itfCallBackType, double, itfiUserData);
  static int useSiDensityCb(itfCallBackType, int, itfiUserData);
  static int dropFactorLateralSpacingCb(itfCallBackType, double, itfiUserData);
  static int dielectricCb(itfCallBackType, itfiDielectric*, itfiUserData);
  static int conductorCb(itfCallBackType, itfiConductor*, itfiUserData);
  static int viaCb(itfCallBackType, itfiVia*, itfiUserData);
  static int variationParamCb(itfCallBackType, itfiVariationParam*, itfiUserData);

  // Parser
  int parse_technology(const char*);
  int parse_globalTemperature(double);
  int parse_backgroundEr(double);
  int parse_halfNodeScaleFactor(double);
  int parse_useSiDensity(int);
  int parse_dropFactorLateralSpacing(double);
  int parse_conductor(const itfiConductor&);
  int parse_dielectric(const itfiDielectric&);
  int parse_via(const itfiVia&);
  int parse_variation_param(const itfiVariationParam&);

  // Members
  std::shared_ptr<ItfService> _itf_service{nullptr};
  std::string _fname;
  std::shared_ptr<IrcProcessCorner> _process_corner{std::make_shared<IrcProcessCorner>()};
};

}  // namespace ircx