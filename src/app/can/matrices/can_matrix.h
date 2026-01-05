/*
 *
 *
 *
 */

#ifndef _CAN_MATRIX_H_
#define _CAN_MATRIX_H_

    #include "drivers/mcu.h"

    /** \enum tp_control_e
     * \brief Значения Control byte для транспортного протокола
     */
    typedef enum {
        TP_CM_RTS           = 16,
        TP_CM_CTS           = 17,
        TP_CM_EndOfMsgACK   = 19,
        TP_CM_BAM           = 32,
        TP_Conn_Abort       = 255
    } tp_control_e;

    #pragma pack(push, 1)
        typedef union {
            uint32_t id;
            struct {
                uint32_t src         :8;    /* Source Address (8-bit) */
                uint32_t dest        :8;
                uint32_t reserved    :16;
            } from_tester;
            struct {
                uint32_t src         :8;    /* Source Address (8-bit) */
                uint32_t pgn        :18;    /* Parameter Group Number (18-bit) */
                uint32_t priority    :3;    /* Priority (3-bit) */
                uint32_t Reserved    :3;
            } parts;
        } j1939_header_t;
    #pragma pack(pop)
    
    ////////////////////////////////////////////////////////////////////////////
    // Структуры запросов различных сервисов
    // 
    ////////////////////////////////////////////////////////////////////////////
    #pragma pack(push, 1)
    
        // SERVICE_READ_DATA_BY_IDENTIFIER = 0x22
        typedef struct {
            // Определено в data_identifier_e
            uint16_t data_identifier;
            uint8_t bytes[4];
        } req_read_data_by_id;
    
        // SERVICE_READ_DATA_BY_IDENTIFIER = 0x2E
        typedef struct {
            // Определено в data_identifier_e
            uint16_t data_identifier;
            uint8_t bytes[4];
        } req_write_data_by_id;
    
        // SERVICE_SESSION_CONTROL = 0x10
        typedef struct {
            /* ProgrammingSession               [0x02]
             * extendedDiagnosticSession        [0x03]
             * safetySystemDiagnosticSession    [0x04]
             */
            uint8_t diagnostic_session_type; 
            uint8_t bytes[5];
        } req_session_control;

        // SUCCESS ANSWER SERVICE_SESSION_CONTROL = 0x10
        typedef struct {
            uint8_t diagnostic_session_type; 
            uint16_t p2_server; // Время необходимое блоку для обработки полученного сообщения запроса и формирование ответного сообщения.
            uint16_t p_2_server; // Увеличенное время отправки ответного сообщения после передачи сообщения с NRC 78 (hex).
            uint8_t bytes[1];
        } ans_session_control;

        // SERVICE_CONTROL_DTC_SETTING = 0x85
        typedef struct {
            /* ISOSAEReserved   [0x00]
             * on               [0x01]
             * off              [0x02]
             */
            uint8_t dtc_setting_type; 
            uint8_t parameters[5];
        } req_control_dtc_setting;

        // SERVICE_CONTROL_DTC_SETTING = 0x85
        typedef struct {
            /* enableRxAndTx        [0x00]
             * enableRxAndDisableTx [0x01]
             * disableRxAndEnableTx [0x02]
             * disableRxAndTx       [0x03]
             */
            uint8_t control_type; 
            uint8_t communication_type;
            uint8_t node_identification_number_high;
            uint8_t node_identification_number_low;
            uint8_t bytes[2];
        } req_communication_control;

        // SERVICE_SECURITY_ACCESS = 0x27
        typedef struct {
            /* requestSeed      [0x01]
             * sendKey          [0x02]
             */
            uint8_t security_access_type;
            uint16_t key;
            uint8_t bytes[3];
        } req_security_access;

        typedef struct {
            uint8_t security_access_type;
            uint16_t seed;
            uint8_t bytes[3];
        } ans_security_access;

        typedef struct {
            uint32_t group_of_dtc   : 24;
            uint32_t byte1          : 8; // для корректного выравнивания
            uint8_t bytes[2];
        } req_clear_diagnostic_info;

        typedef struct {
            uint8_t reset_type;
            uint8_t bytes[5];
        } req_ecu_reset;

        typedef struct {
            uint8_t reset_type;
            uint8_t power_down_time;
            uint8_t bytes[4];
        } ans_ecu_reset;

        typedef union {
            uint8_t                     bytes[6];
            req_read_data_by_id         rdbi;
            req_write_data_by_id        wdbi;
            req_session_control         sc;
            ans_session_control         sc_ans;
            req_control_dtc_setting     cdtcs;
            req_communication_control   cc;
            req_security_access         sa_req;
            ans_security_access         sa_ans;
            req_clear_diagnostic_info   cdi;
            req_ecu_reset               er_req;
            ans_ecu_reset               er_ans;
        } single_frame_data_u;
        
        // ----------------------------
        // Структуры ответов на запросы
        // ----------------------------
        
        // Ответ на запрос по чтению параметра (RDBI)
        typedef struct {
            uint8_t service_id;
            uint16_t data_identifier;
            uint8_t param_data[3];
        } answer_read_data_by_id;

        // Ответ на запрос по записи параметра (WDBI)
        typedef struct {
            uint8_t service_id;
            uint16_t data_identifier;
            uint8_t param_data[3];
        } answer_write_data_by_id;

        typedef struct {
            uint8_t service_id;
            uint8_t param_data[5]; 
        } common_answer;

        typedef union {
            uint8_t                     bytes[6];
            common_answer               common;
            answer_read_data_by_id      rdbi;
            answer_write_data_by_id     wdbi;
        } first_frame_data_u;

        typedef struct {
            uint8_t data_length         :4;
            uint8_t frame_type          :4;
            uint8_t data[7];
        } data_s;

        typedef struct {
            // после PCI - 1 байт
            uint8_t data_length         :4;     //
            uint8_t frame_type          :4;     //
            uint8_t service_id;                 // SID идентификатор сервиса
            single_frame_data_u         data;   //
        } single_frame_s; // Single Frame

        typedef struct {
            uint8_t data_length_h       :4;
            uint8_t frame_type          :4;
            uint8_t data_length_l;          // Количество байт данных
            first_frame_data_u          data;
        } first_frame_s ; // First Frame (Первый фрейм из серии фреймов)

        typedef struct {
            uint8_t serial_number       :4;
            uint8_t frame_type          :4;
            uint8_t data[7];
        } consecutive_frame_s; // Consecutive Frame (последующий фрейм)

        typedef struct {
            uint8_t flow_status         :4;
            uint8_t frame_type          :4;
            uint8_t block_size;
            uint8_t sep_time;
            uint8_t data[5];
        } flow_control_fram_s; // Flow control Frame (фрейм управления потоком)

        // Формируется при ошибке в запросе от диагностического оборудования
        typedef struct {
            uint8_t data_length         :4;     //
            uint8_t frame_type          :4;     //
            uint8_t error_id; // по умолчанию 0x7f
            uint8_t service_id;
            uint8_t response_code;
            uint8_t data[4];
        } error_frame_s;

        typedef union {
            data_s              data;
            single_frame_s SF;
            first_frame_s FF;
            consecutive_frame_s CF;
            flow_control_fram_s FCF;
            error_frame_s EF;
        } UDS_t;

        typedef union {
            uint8_t bytes[8];
            uint32_t lwords[2];
            
            UDS_t UDS;
            
            ////////////////////////////////////////////////////////////////////
            ////////////////////////////////////////////////////////////////////
            ////////////////////////////////////////////////////////////////////
            // Transport Protocol
            ////////////////////////////////////////////////////////////////////
            
            /** \union ID_18ECFF00
             * PGN 60416, 418184960, Connection Management
             */
            union {
                
                /** \struct struct_CM_RTS
                 * \brief Connection Mode Request to Send
                 */
                struct struct_CM_RTS {
                    uint8_t  SPN2556; /**< Control Byte (16) */
                    uint16_t SPN2557; /**< Totla message size */
                    uint8_t  SPN2558; /**< Total number of packeted */
                    uint32_t SPN2559:8; /**< Maximum number of packeted */
                    uint32_t SPN2560:24; /**< PGN of packeted message */
                } RTS;
                
                /** \struct struct_CM_CTS
                 * \brief Connection Mode Clear to Send
                 */
                struct struct_CM_CTS {
                    uint8_t  SPN2556; /**< Control Byte (17) */
                    uint8_t  SPN2561; /**< Number of packet */
                    uint8_t  SPN2562; /**< Next packet number to be sent */
                    uint8_t  reserved0;
                    uint32_t reserved1:8;
                    uint32_t SPN2563:24; /**< PGN of packeted message */
                } CTS;
                
                /** \struct struct_CM_EndOfMsgACK
                 * \brief End of Message Acknowledgment
                 */
                struct struct_CM_EndOfMsgACK {
                    uint8_t  SPN2556; /**< Control Byte (19) */
                    uint16_t SPN2564; /**< Total Message size */
                    uint8_t  SPN2565; /**< Total Number of Packets */
                    uint32_t Reserved:8;
                    uint32_t SPN2566:24; /**< PGN of packeted message */
                } EndOfMsgACK;
                
                /** \struct struct_CM_BAM
                 * \brief Broadcast Announce Message
                 */
                struct struct_CM_BAM {
                    uint8_t  control_byte; /**< SPN2556 Control Byte (32) */
                    uint16_t total_message_size; /**< SPN2567 Total Message Size */
                    uint8_t  total_number_of_packets; /**< SPN2568 Total Number of Packets */
                    
                    uint32_t PGN:24; /**< SPN2569 PGN of packeted message */
                    uint32_t maximum_number_of_packets:8;
                } BAM;
                
                /** \struct struct_Conn_Abort
                 * \brief Connection Abort
                 */
                struct struct_Conn_Abort {
                    uint8_t  SPN2556; /**< Control Byte (255) */
                    uint8_t  SPN2570; /**< Connection Abort Reason */
                    uint16_t reserved0;
                    uint32_t reserved1:8;
                    uint32_t SPN2571:24; /**< PGN of packeted message */
                } Abort;

            } CM; /* ID18ECFF00 TP_CM */
            
            /** \struct ID_18EBFF00
             * \brief PGN 60160, 418119424, Data Transfer
             */
            struct ID_18EBFF00 {
                uint8_t sequence_number; /**< SPN2572 Sequence Number */
                uint8_t packetized_data[7]; /**< SPN2573 Packetized Data */
            } DT; /* ID18EBFF00 DT */

        } j1939_data_t;

        typedef struct {
            j1939_header_t header;
            j1939_data_t data;
            uint8_t data_length;
        } j1939_message_t;

    #pragma pack(pop)
       
    #define first_frame                     (frame->FF)
    #define first_frame_rdbi                (frame->FF.data.rdbi)
    #define first_frame_wdbi                (frame->FF.data.wdbi)

    // Общая длина получаемых данных в пакете
    #define first_frame_dl()                ((uint8_t)(((frame->FF.data_length_h) << 8) | (frame->FF.data_length_l)))

    // ---------
    // DM1SINGLE
    // ---------
    #define SET_DM1SINGLE_SPN(SPN)      message.data.DM1SINGLE.SPN_1214_L = (uint16_t)(SPN >> 3);\
                                        message.data.DM1SINGLE.SPN_1214_H = (uint8_t)(SPN & 0x7);
    #define SET_DM1SINGLE_FMI(FMI)      message.data.DM1SINGLE.SPN_1215   = (uint8_t)FMI;
    #define SET_DM1SINGLE_OC(OC)        message.data.DM1SINGLE.SPN_1216   = (uint8_t)OC;
    #define SET_DM1SINGLE_CM(CM)        message.data.DM1SINGLE.SPN_1706   = (uint8_t)CM;
    
    #define SET_DM1SINGLE(DTC)          SET_DM1SINGLE_SPN(DTC->format.SPN)\
                                        SET_DM1SINGLE_FMI(DTC->format.FMI)\
                                        SET_DM1SINGLE_OC(DTC->format.OC)\
                                        SET_DM1SINGLE_CM(DTC->format.CM)

    #define SET_DM1SINGLE_STATIC(DTC)   SET_DM1SINGLE_SPN(DTC.format.SPN)\
                                        SET_DM1SINGLE_FMI(DTC.format.FMI)\
                                        SET_DM1SINGLE_OC(DTC.format.OC)\
                                        SET_DM1SINGLE_CM(DTC.format.CM)

//    #if (sizeof(j1939_message_t) > 13)
//        #error length structure 'j1939_message_t' > 13 bytes
//    #endif

#endif

