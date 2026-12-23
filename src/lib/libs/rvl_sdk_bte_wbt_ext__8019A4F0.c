/* lib/libs/rvl_sdk_bte_wbt_ext__8019A4F0.c: WBT_ExtCreateRecord. Belongs to lib/libs/rvl_sdk_bte_wbt_ext.c, kept apart because its declarations differ from its neighbours'. */
/* 8019A4F0 size 0xE0 guess: SDP_GetLocalDiRecord / SetLocalDiRecord; else adds UUID 0x1002 attributes */
#include "wb/libs.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file */
typedef struct tSDP_DI_RECORD { /* size 0xFA */
    /* 0x00 */ u16 vendor;
    /* 0x02 */ u16 vendor_id_source;
    /* 0x04 */ u16 product;
    /* 0x06 */ u16 version;
    /* 0x08 */ u8 primary_record;
    /* 0x09 */ char client_executable_url[0xF1];
} tSDP_DI_RECORD;
typedef struct tSDP_DI_GET_RECORD {
    /* 0x00 */ u16 spec_id;
    /* 0x02 */ tSDP_DI_RECORD rec;
} tSDP_DI_GET_RECORD;
void *memset(void *dst, int value, unsigned long size);
u16 SDP_GetLocalDiRecord(tSDP_DI_GET_RECORD *device_info, u32 *p_handle);
u16 SDP_SetLocalDiRecord(tSDP_DI_RECORD *device_info, u32 *p_handle);
u8 SDP_AddUuidSequence(u32 handle, u16 attr_id, u16 num_uuids, u16 *p_uuids);
u8 SDP_AddAttribute(u32 handle, u16 attr_id, u8 attr_type, u32 attr_len, u8 *p_val);

#define SDP_SUCCESS 0
#define UUID_SERVCLASS_PUBLIC_BROWSE_GROUP 0x1002
#define LMP_COMPID_BROADCOM 15
#define DI_VENDOR_ID_SOURCE_BTSIG 1
#define ATTR_ID_BROWSE_GROUP_LIST 5
#define ATTR_ID_EXT_BRCM_VERSION 0x8001
#define UINT_DESC_TYPE 1

/* Makes sure that the console has a Bluetooth description of itself (a "device ID" record) and adds the version
 * number of the Broadcom extensions to it. Returns 1 on success, 0 when the record could not be made. */
u8 WBT_ExtCreateRecord(void) {
    tSDP_DI_GET_RECORD get_device_info;
    u32 sdp_record_handle = 0;
    tSDP_DI_RECORD *p_set_info;
    u8 version[2];
    u16 list = UUID_SERVCLASS_PUBLIC_BROWSE_GROUP;

    /* no record yet: make one with Broadcom as the vendor */
    if (SDP_GetLocalDiRecord(&get_device_info, &sdp_record_handle) != SDP_SUCCESS) {
        p_set_info = &get_device_info.rec;
        memset(p_set_info, 0, sizeof(*p_set_info));
        p_set_info->vendor = LMP_COMPID_BROADCOM;
        p_set_info->vendor_id_source = DI_VENDOR_ID_SOURCE_BTSIG;
        p_set_info->primary_record = 1;
        if (SDP_SetLocalDiRecord(p_set_info, &sdp_record_handle) != SDP_SUCCESS) {
            sdp_record_handle = 0;
            return 0;
        }
    }
    /* make the record visible for searching devices */
    SDP_AddUuidSequence(sdp_record_handle, ATTR_ID_BROWSE_GROUP_LIST, 1, &list);
    /* version 0.1 */
    version[0] = 0;
    version[1] = 1;
    SDP_AddAttribute(sdp_record_handle, ATTR_ID_EXT_BRCM_VERSION, UINT_DESC_TYPE, sizeof(version), version);
    return 1;
}
