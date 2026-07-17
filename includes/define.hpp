#ifndef DEFINE_HPP
# define DEFINE_HPP

# define WIDTH 1920
# define HEIGHT 1080

# define EXIT_SUCCESS 0
# define EXIT_FAILURE 1

# ifdef NDEBUG
    constexpr bool enableValidationLayers = false;
#  else
    constexpr bool enableValidationLayers = true;
# endif

#endif