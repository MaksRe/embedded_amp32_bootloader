
#include <stdbool.h>

#include "ComLogic/charon_SessionAndSerivceControl.h"
#include "Common/charon_negativeResponse.h"
#include "HSDI/charon_interface_clock.h"

#define random_seed()   (uint16_t)(charon_interface_clock_getTime() * 0xABCD);

typedef enum {
    REQUEST_SEED    = 0x01,
    SEND_KEY        = 0x02
} security_access_type_e;

static bool session_access = false; // текущий статус доступа
static uint16_t current_seed = 0; // промежуточное значение для расчета key

/*******************************************************************************
 * Расчет KEY для получения доступа к закрытым параметрам
 */
static inline uint16_t calc_key(uint16_t seed)
{
    return (seed ^ 0xAA55) | seed;
}

uds_responseCode_t charon_SecurityAccess (const uint8_t * receiveBuffer, uint32_t receiveBufferSize)
{
    uds_responseCode_t result = uds_responseCode_PositiveResponse;

    // receiveBuffer[0] - service SecurityAccess (0x27)
    security_access_type_e security_access_type = (security_access_type_e)receiveBuffer[1];

    switch (security_access_type)
    {
        case REQUEST_SEED:
        {
            // Если процедура уже была пройдена и активен доступ,
            // то формируем нулевой SEED
            if (session_access)
                current_seed = 0;
            else // Расчет SEED
                current_seed = random_seed();

            // SID                  = 1 байт
            // security_access_type = 1 байт
            // SEED                 = 2 байта
            PACKED_STRUCT(anonym) {
                uint8_t sid;
                uint8_t security_access_type;
                uint16_t seed;
            } reply_to_request = {
                .sid = (uint8_t)uds_sid_SecurityAccess | (uint8_t)uds_sid_PositiveResponseMask,
                .security_access_type = REQUEST_SEED,
                .seed = current_seed
            };

            charon_sscTxMessage((uint8_t*)&reply_to_request, sizeof(reply_to_request));

            break;
        }
        case SEND_KEY:
        {
            uint16_t key = (receiveBuffer[2] << 8) | receiveBuffer[3];
            uint16_t true_key = calc_key(current_seed);

            if (true_key == key)
            {
                session_access = true;

                // SID                  = 1 байт
                // security_access_type = 1 байт
                PACKED_STRUCT(anonym) {
                    uint8_t sid;
                    uint8_t security_access_type;
                } reply_to_key = {
                    .sid = (uint8_t)uds_sid_SecurityAccess | (uint8_t)uds_sid_PositiveResponseMask,
                    .security_access_type = SEND_KEY
                };
                
                charon_sscTxMessage((uint8_t*)&reply_to_key, sizeof(reply_to_key));

            }
            else
            {
                // Неверный ключ
                result = uds_responseCode_InvalidKey;
                
                charon_sendNegativeResponse(result, uds_sid_SecurityAccess);
            }

            break;
        }
        default:
        {
            // подфункция (security_access_type) не поддерживается
            result = uds_responseCode_SubfunctionNotSupported;
            
            charon_sendNegativeResponse(result, uds_sid_SecurityAccess);
        
            break;
        }
    }
    
    return result;
}

bool charon_SecurityAccess_state(void)
{
    return session_access;
}
