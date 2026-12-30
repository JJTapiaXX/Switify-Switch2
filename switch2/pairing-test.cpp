#include "s2_pairing.hpp"
#include <cassert>
#include <iostream>
int main(){
 using nlohmann::json;
 using namespace switify_s2;
 for (const auto& prior : {"deviceType","SPEAKER"}) {
   json original={{"status",101},{"deviceID","device-test"},{"publicKey","session-test"},
     {"deviceType",prior},{"scope","streaming,client-authorization-universal"},
     {"remoteName",deviceName},{"resolverVersion","0"},{"version","2.7.1"}};
   for(const char* id : {"fixture-A","fixture-B"}) {
     auto reply=json::parse(pairingInfo(original.dump(),id));
     assert(reply.at("clientID")==id && reply.at("scope")=="streaming");
     assert(reply.at("version")=="2.9.0" && reply.at("resolverVersion")=="1");
     assert(reply.at("supported_capabilities")==1 && reply.at("tokenType")=="default");
     assert(reply.at("availability")=="" && reply.at("spotifyError")==0);
     assert(reply.at("deviceType")=="SPEAKER");
     for(auto key:{"deviceID","publicKey","status","remoteName"}) assert(original.at(key)==reply.at(key));
     assert(!reply.contains("authData") && !reply.contains("username"));
   }
 }
 assert(std::string(credentialsPath)!="/config/Switify/credentials.json");
 std::cout<<"Pairing metadata tests passed\n";
}
