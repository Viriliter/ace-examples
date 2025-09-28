#include "HelloS.h"
#include <tao/corba.h>
#include <orbsvcs/CosNamingC.h>
#include <iostream>

class Hello_i : public virtual POA_HelloModule::Hello {
public:
  char* say_hello() override {
    std::cout << "Hello_i::say_hello() called!" << std::endl;
    return CORBA::string_dup("Hello from the CORBA Naming Service server!");
  }
};

int main(int argc, char* argv[]) {
  try {
    // Initialize ORB
    CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

    // Get RootPOA & activate POA Manager
    CORBA::Object_var poa_obj = orb->resolve_initial_references("RootPOA");
    PortableServer::POA_var root_poa = PortableServer::POA::_narrow(poa_obj);
    PortableServer::POAManager_var poa_mgr = root_poa->the_POAManager();
    poa_mgr->activate();

    // Create servant
    PortableServer::Servant_var<Hello_i> hello_servant = new Hello_i;

    // Register servant with POA
    PortableServer::ObjectId_var oid = root_poa->activate_object(hello_servant.in());
    CORBA::Object_var ref = root_poa->id_to_reference(oid);
    HelloModule::Hello_var hello_ref = HelloModule::Hello::_narrow(ref);

    // Get Naming Service reference
    CORBA::Object_var ns_obj = orb->resolve_initial_references("NameService");
    CosNaming::NamingContext_var nc = CosNaming::NamingContext::_narrow(ns_obj);

    if (CORBA::is_nil(nc)) {
      std::cerr << "Failed to resolve NameService" << std::endl;
      return 1;
    }

    // Bind object in Naming Service as "HelloService"
    CosNaming::Name name;
    name.length(1);
    name[0].id = CORBA::string_dup("HelloService");

    nc->rebind(name, hello_ref);

    std::cout << "Hello server registered with Naming Service as 'HelloService'." << std::endl;

    // Run ORB
    orb->run();

    // Cleanup
    root_poa->destroy(1, 1);
    orb->destroy();
  }
  catch (const CORBA::Exception& ex) {
    std::cerr << "CORBA exception in server: " << ex << std::endl;
    return 1;
  }

  return 0;
}
