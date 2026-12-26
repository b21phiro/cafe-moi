#ifndef CAFEMOI_POINTER_H
#define CAFEMOI_POINTER_H

#include <SFML/System/Vector2.hpp>

namespace sf { class Window; }

class pointer
{
public:

  pointer();

  void update(const sf::Window& window);

  [[nodiscard]] bool was_action_pressed() const;
  [[nodiscard]] bool was_action_released() const;

  [[nodiscard]] sf::Vector2i get_position() const;

private:

  sf::Vector2i m_position;

  bool m_is_action_down_now;
  bool m_was_action_down_before;

};

#endif
