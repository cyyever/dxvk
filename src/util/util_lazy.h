#pragma once

#include <memory>
#include <mutex>
#include <utility>

namespace dxvk {

  /**
   * \brief Lazy-initialized object
   * 
   * Creates an object on demand with
   * the given constructor arguments.
   */
  template<typename T>
  class Lazy {

  public:

    template<typename... Args>
    T& get(Args&&... args) {
      std::call_once(m_once, [&] {
        m_object = std::make_unique<T>(std::forward<Args>(args)...);
      });
      return *m_object;
    }

  private:

    std::once_flag    m_once;
    std::unique_ptr<T> m_object;

  };

}
