#include "fish/color_presets.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool condition, const char *message) {
  if (!condition)
    throw std::runtime_error(message);
}
} // namespace
int main() {
  using namespace bettabyte;
  try {
    check(fish::body_lateral_offset(-1, 1, 1, 1, 0) == 0, "Disabled animation still bent the body");
    check(fish::body_lateral_offset(0.9F, 1, 1, 1, 2) == 0, "Body wave displaced the head");
    check(std::abs(fish::body_lateral_offset(-1, 0, 0.6F, 1, 1)) >
              2 * std::abs(fish::body_lateral_offset(-1, 0, 0.6F, 0, 1)),
          "Turning did not increase body curvature");
    for (std::size_t i = 0; i < fish::variety_ids.size(); ++i) {
      const auto variety = static_cast<fish::Variety>(i);
      check(fish::parse_variety(fish::id(variety)) == variety, "Variety ID round trip failed");
      const auto form = fish::form(variety);
      const auto envelope = fish::envelope(variety, false);
      for (int a = 0; a <= 80; ++a)
        for (int r = 0; r <= 14; ++r) {
          const auto p = fish::tail_point(form, static_cast<float>(a) / 80,
                                          static_cast<float>(r) / 14, 1.2F, 0.6F, 1);
          check(std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z),
                "Invalid tail geometry");
          check(std::abs(p.x * form.body_length) < envelope.x, "Tail exceeds horizontal envelope");
          check(std::abs(p.y * form.body_height) < envelope.y, "Tail exceeds vertical envelope");
          for (float pitch : {-fish::maximum_swim_pitch, 0.0F, fish::maximum_swim_pitch}) {
            const float projected =
                p.x * form.body_length * std::sin(pitch) + p.y * form.body_height * std::cos(pitch);
            check(std::abs(projected) < envelope.y, "Pitching tail exceeds vertical envelope");
          }
        }
      for (int a = 0; a <= 56; ++a)
        for (float sign : {-1.0F, 1.0F}) {
          const auto p = fish::ribbon_point(form, static_cast<float>(a) / 56, 1, sign, 1, 0, 1);
          check(std::isfinite(p.x) && std::isfinite(p.y), "Invalid dorsal/anal geometry");
        }
    }
    const auto half = fish::form(fish::Variety::Halfmoon),
               short_fin = fish::form(fish::Variety::Plakat);
    const auto still = fish::tail_point(half, 0.3F, 1, 0, 0, 0);
    check((fish::tail_point(half, 0.3F, 1, 4, 2, 0) - still).length_squared() == 0,
          "Disabling animation did not freeze the tail");
    check(std::abs(fish::tail_point(half, 0.3F, 1, 1, 0, 1).z -
                   fish::tail_point(half, 0.3F, 1, 1, 1, 1).z) > 0.01F,
          "Tail does not respond to propulsion phase");
    check(short_fin.tail_length < half.tail_length * 0.6F, "Plakat did not shorten tail");
    const auto split = fish::form(fish::Variety::Doubletail);
    const auto middle = fish::tail_point(split, 0.5F, 1, 0, 0, 0),
               lobe = fish::tail_point(split, 0.25F, 1, 0, 0, 0);
    check(std::abs(middle.x + 0.94F) < std::abs(lobe.x + 0.94F) * 0.3F, "Doubletail has no cleft");
    const auto crown = fish::form(fish::Variety::Crowntail);
    const auto spike = fish::tail_point(crown, 0.5F, 1, 0, 0, 0),
               web = fish::tail_point(crown, 0.525F, 1, 0, 0, 0);
    check(std::abs(spike.x + 0.94F) > std::abs(web.x + 0.94F) * 1.4F,
          "Crowntail has no reduced webbing");
    check(fish::form(fish::Variety::ElephantEar).pectoral_size > 2, "Elephant ears not enlarged");
    check(fish::form(fish::Variety::GiantPlakat).body_height > 1.2F, "Giant Plakat is not stout");
    check(fish::form(fish::Variety::Alien).head < 1, "Alien head is not reduced");
    const auto veil = fish::tail_point(fish::form(fish::Variety::Veiltail), 0.5F, 1, 0, 0, 0);
    check(veil.y < -0.4F, "Veiltail does not droop");

    config::Settings::Fish settings;
    settings.variety = fish::Variety::Crowntail;
    settings.size = 0.55F;
    settings.elephant_ears = true;
    const auto presets = fish::color_presets();
    check(presets.size() == 17, "Common color presets missing");
    for (std::size_t i = 0; i < presets.size(); ++i) {
      fish::apply_color_preset(settings, i);
      const auto file = std::filesystem::path(BETTABYTE_SOURCE_DIR) / "presets" / "colors" /
                        (std::string(presets[i].id) + ".json");
      const auto exported = config::load(file, true);
      check(exported.valid && exported.message.empty() &&
                fish::selected_color_preset(exported.settings.fish) == static_cast<int>(i),
            "JSON color preset differs from built-in palette");
      check(fish::selected_color_preset(settings) == static_cast<int>(i),
            "Palette not identifiable");
      check(settings.variety == fish::Variety::Crowntail && settings.size == 0.55F &&
                settings.elephant_ears,
            "Color preset changed anatomy");
      bool body_changed = false, fin_changed = false;
      for (int x = 0; x < 40; ++x)
        for (int y = 0; y < 40; ++y) {
          const float a = static_cast<float>(x) / 40, b = static_cast<float>(y) / 40;
          const auto body = fish::body_color(settings, a, b), fin = fish::fin_color(settings, a, b);
          check(body == fish::body_color(settings, a, b), "Pigment is not deterministic");
          body_changed = body_changed || body != settings.body;
          fin_changed = fin_changed || fin != settings.fins;
          for (auto c : {body, fin})
            check(c.r >= 0 && c.r <= 255 && c.g >= 0 && c.g <= 255 && c.b >= 0 && c.b <= 255,
                  "Invalid pigment color");
        }
      if (presets[i].pattern == fish::Pattern::Solid)
        check(!body_changed && !fin_changed, "Solid preset has color patches");
      if (presets[i].pattern == fish::Pattern::Dalmatian)
        check(!body_changed && fin_changed, "Dalmatian spots must be fin-only");
      if (presets[i].pattern == fish::Pattern::Marble ||
          presets[i].pattern == fish::Pattern::Multicolor)
        check(body_changed && fin_changed, "Body/fin patches missing");
    }
    fish::apply_color_preset(settings, 10);
    check(fish::fin_color(settings, 0.4F, 0.5F) == settings.fins &&
              fish::fin_color(settings, 0.4F, 0.9F) == settings.accent,
          "Butterfly band is not distinct");
    check(!fish::parse_variety("unknown") && !fish::parse_pattern("unknown"),
          "Unknown IDs accepted");
    for (std::size_t i = 0; i < fish::variety_ids.size(); ++i) {
      const auto file = std::filesystem::path(BETTABYTE_SOURCE_DIR) / "presets" / "varieties" /
                        (std::string(fish::variety_ids[i]) + ".json");
      const auto example = config::load(file, true);
      check(example.valid && example.settings.fish.variety == static_cast<fish::Variety>(i),
            "Variety example is missing or invalid");
    }
    std::cout << "Eight forms, fin signatures, envelopes, and 17 pigment presets passed.\n";
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
