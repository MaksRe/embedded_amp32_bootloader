
#ifndef CHARON_SECURITY_ACCESS_H_
#define CHARON_SECURITY_ACCESS_H_

    uds_responseCode_t charon_SecurityAccess (const uint8_t * receiveBuffer, uint32_t receiveBufferSize);
    bool charon_SecurityAccess_state(void);

#endif
