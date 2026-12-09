#include "core/application.h"

int main(int argc, char **argv) {
  const bettabyte::Application application;
  return application.run(argc, argv);
}
