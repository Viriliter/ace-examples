#include "HelloC.h"
#include <iostream>

int main(int argc, char* argv[]) {
  try {
    if (argc != 2) {
      std::cerr << "Usage: " << argv[0] << " <ior>" << std::endl;
      return 1;
    }

    CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

    CORBA::Object_var obj = orb->string_to_object(argv[1]);

    HelloApp::Hello_var hello = HelloApp::Hello::_narrow(obj.in());

    if (CORBA::is_nil(hello.in())) {
      std::cerr << "Nil reference" << std::endl;
      return 1;
    }

    CORBA::String_var response = hello->sayHello();
    std::cout << "Server replied: " << response.in() << std::endl;

    orb->destroy();
  } catch (const CORBA::Exception& ex) {
    ex._tao_print_exception("Client");
    return 1;
  }
  return 0;
}
