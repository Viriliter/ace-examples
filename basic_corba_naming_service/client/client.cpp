#include "HelloC.h"
#include <tao/corba.h>
#include <orbsvcs/CosNamingC.h>
#include <iostream>

int main(int argc, char* argv[]) {
  try {
    // Initialize ORB
    CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

    // Get reference to Naming Service
    CORBA::Object_var ns_obj = orb->resolve_initial_references("NameService");
    CosNaming::NamingContext_var nc = CosNaming::NamingContext::_narrow(ns_obj);

    if (CORBA::is_nil(nc)) {
      std::cerr << "Failed to resolve NameService" << std::endl;
      return 1;
    }

    // Lookup object named "HelloService"
    CosNaming::Name name;
    name.length(1);
    name[0].id = CORBA::string_dup("HelloService");

    CORBA::Object_var obj = nc->resolve(name);
    HelloModule::Hello_var hello = HelloModule::Hello::_narrow(obj);

    if (CORBA::is_nil(hello)) {
      std::cerr << "HelloService reference is nil" << std::endl;
      return 1;
    }

    // Call method
    CORBA::String_var response = hello->say_hello();
    std::cout << "Client received: " << response.in() << std::endl;

    orb->destroy();
  }
  catch (const CORBA::Exception& ex) {
    std::cerr << "CORBA exception in client: " << ex << std::endl;
    return 1;
  }

  return 0;
}
