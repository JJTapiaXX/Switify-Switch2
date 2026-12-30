#include <assert.h>
#include <string.h>
#include <pb_decode.h>
#include "protobuf/authentication.pb.h"
int main(void){
 const unsigned char reply[]={82,4,'d','e','m','o',160,1,0,200,1,0,240,1,1,194,2,3,1,2,3};
 APWelcome w=APWelcome_init_zero;
 pb_istream_t s=pb_istream_from_buffer(reply,sizeof reply);
 assert(pb_decode(&s,APWelcome_fields,&w));
 assert(!strcmp(w.canonical_username,"demo") && w.reusable_auth_credentials_type==AuthenticationType_AUTHENTICATION_STORED_SPOTIFY_CREDENTIALS);
 assert(w.reusable_auth_credentials.size==3 && w.reusable_auth_credentials.bytes[2]==3);
 s=pb_istream_from_buffer(reply,sizeof reply-1);
 assert(!pb_decode(&s,APWelcome_fields,&w));
 return 0;
}
