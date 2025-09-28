#include "HelloC.h"
#include "HelloS.h"
#include "tao/corba.h"
#include "ace/streams.h"

class Hello_i : public virtual POA_HelloApp::Hello {
public:
  void say_hello() override {
    ACE_DEBUG((LM_DEBUG, "Server: Hello invoked!\n"));
  }
};

int main(int argc, char* argv[]) {
  try {
    CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

    CORBA::Object_var obj = orb->resolve_initial_references("RootPOA");
    PortableServer::POA_var poa = PortableServer::POA::_narrow(obj.in());
    PortableServer::POAManager_var mgr = poa->the_POAManager();

    Hello_i* hello_impl = new Hello_i();
    PortableServer::ObjectId_var oid = poa->activate_object(hello_impl);

    CORBA::Object_var ref = hello_impl->_this();

    // Publish IOR using multicast (UIPMC)
    CORBA::String_var ior = orb->object_to_string(ref.in());
    ACE_DEBUG((LM_DEBUG, "Server IOR: %s\n", ior.in()));

    // Multicast IOR so clients can discover it
    orb->object_to_string(ref.in()); // ensures reference is ready

    mgr->activate();
    orb->run();

    poa->destroy(1, 1);
    orb->destroy();
  } catch (const CORBA::Exception& ex) {
    ex._tao_print_exception("Server exception:");
  }
  return 0;
}
