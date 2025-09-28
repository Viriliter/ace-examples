#include "HelloS.h"
#include "ace/OS_NS_unistd.h"
#include <iostream>

class Hello_i : public virtual POA_HelloApp::Hello {
public:
  virtual char* sayHello() {
    std::cout << "sayHello() invoked" << std::endl;
    return CORBA::string_dup("Hello from the server!");
  }
};

int main(int argc, char* argv[]) {
  try {
    CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

    CORBA::Object_var poa_obj =
        orb->resolve_initial_references("RootPOA");
    PortableServer::POA_var root_poa =
        PortableServer::POA::_narrow(poa_obj.in());
    PortableServer::POAManager_var poa_manager = root_poa->the_POAManager();

    Hello_i* hello_impl = new Hello_i();

    PortableServer::ObjectId_var id =
        root_poa->activate_object(hello_impl);

    CORBA::Object_var obj = hello_impl->_this();

    CORBA::String_var ior = orb->object_to_string(obj.in());
    std::cout << ior.in() << std::endl;

    poa_manager->activate();
    orb->run();
  } catch (const CORBA::Exception& ex) {
    ex._tao_print_exception("Server");
    return 1;
  }
  return 0;
}
