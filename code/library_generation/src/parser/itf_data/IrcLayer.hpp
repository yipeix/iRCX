#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "itfiConductor.hpp"
#include "itfiDielectric.hpp"
#include "itfiVia.hpp"

namespace ircx {

using namespace itf;

enum class IrcLayerType { kDielectric, kConductor, kVia };

class IrcLayer {
 public:
  // constructor
  explicit IrcLayer(IrcLayerType);
  virtual ~IrcLayer() = default;

  // getter
  IrcLayerType get_type() const;
  int16_t get_id() const;
  std::optional<uint8_t> get_order() const;
  double get_height() const;
  virtual std::string get_name() const = 0;
  virtual double get_layer_thickness() const = 0;

  // setter
  void set_id(int16_t);
  void set_order(uint8_t);
  void set_height(double);

  // function

 private:
  IrcLayerType _type;
  int16_t _id;                    // refer to the order in .itf file
  std::optional<uint8_t> _order;  // refer to the order in .tlef file
  double _height;                 // Units: micron
};

class IrcLayerConductor : public IrcLayer, public itfiConductor {
 public:
  // constructor
  IrcLayerConductor();
  explicit IrcLayerConductor(const itfiConductor&);
  ~IrcLayerConductor();

  // getter
  virtual std::string get_name() const override;
  virtual double get_layer_thickness() const override;
  int32_t get_width() const;

  // setter
  void set_width(int32_t);

  // function
  void query_crt_vs_si_width(double, std::optional<double>&, std::optional<double>&) const;

 private:
  // members
  int32_t _width;
};

class IrcLayerDielectric : public IrcLayer, public itfiDielectric {
 public:
  // constructor
  IrcLayerDielectric();
  explicit IrcLayerDielectric(const itfiDielectric&);
  ~IrcLayerDielectric();

  // getter
  virtual std::string get_name() const override;
  virtual double get_layer_thickness() const override;

  // setter

  // function

 private:
  // members
};

class IrcLayerVia : public IrcLayer, public itfiVia {
 public:
  // constructor
  IrcLayerVia();
  explicit IrcLayerVia(const itfiVia&);
  ~IrcLayerVia();

  // getter
  virtual std::string get_name() const override;
  virtual double get_layer_thickness() const override;
  double get_bot_height() const;
  double get_top_height() const;

  // setter
  void set_top_height(double);

  // function
  double query_rpv_vs_area(double) const;
  void query_crt_vs_area(double, std::optional<double>&, std::optional<double>&) const;

 private:
  // members
  double _top_height;
};

class IrcLayers {
 public:
  // constructor
  IrcLayers() = default;
  ~IrcLayers();

  // getter
  std::vector<IrcLayer*>& get_layers();
  std::vector<IrcLayerConductor*>& get_conductor_layers();
  std::vector<IrcLayerDielectric*>& get_dielectric_layers();
  std::vector<IrcLayerVia*>& get_via_layers();
  IrcLayer* get_uppermost_layer_by_order() const;
  IrcLayer* get_lowermost_layer_by_order() const;

  // setter
  void add_conductor_layer(IrcLayerConductor*);
  void add_dielectric_layer(IrcLayerDielectric*);
  void add_via_layer(IrcLayerVia*);

  // function
  void clear();
  IrcLayer* find_layer(uint8_t) const;
  IrcLayer* find_layer(const std::string&) const;
  IrcLayerConductor* find_conductor_layer(uint8_t) const;
  IrcLayerConductor* find_conductor_layer(const char*) const;
  IrcLayerVia* find_via_layer(uint8_t) const;
  IrcLayerDielectric* find_diel_below(IrcLayerConductor*) const;
  IrcLayerDielectric* find_diel_below(double) const;
  IrcLayerDielectric* find_diel_above(double) const;
  IrcLayerDielectric* find_diel(int16_t) const;
  IrcLayerDielectric* find_diel(const char*) const;
  bool is_lowermost_diel(int16_t) const;

 private:
  // members
  std::vector<IrcLayer*> _layers;
  std::vector<IrcLayerConductor*> _conductor_layers;
  std::vector<IrcLayerDielectric*> _dielectric_layers;
  std::vector<IrcLayerVia*> _via_layers;
};

}  // namespace ircx