#include "HelloC.h"
#include "tao/corba.h"
#include "ace/streams.h"

int main(int argc, char* argv[]) {
  try {
    CORBA::ORB_var orb = CORBA::ORB_init(argc, argv);

    // Use multicast discovery
    CORBA::Object_var obj =
      orb->string_to_object("corbaloc:iiop:1.0@239.255.0.1:12345/Hello");

    HelloApp::Hello_var hello = HelloApp::Hello::_narrow(obj.in());
    if (CORBA::is_nil(hello.in())) {
      ACE_ERROR_RETURN((LM_ERROR, "Invalid reference\n"), 1);
    }

    hello->say_hello();

    orb->destroy();
  } catch (const CORBA::Exception& ex) {
    ex._tao_print_exception("Client exception:");
  }
  return 0;
}
