/*
 * Copyright (c) 2018, 2020 The Linux Foundation. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *  * Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *  * Redistributions in binary form must reproduce the above
 *    copyright notice, this list of conditions and the following
 *    disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 *  * Neither the name of The Linux Foundation nor the names of its
 *    contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS" AND ANY EXPRESS OR IMPLIED
 * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS
 * BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN
 * IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * Changes from Qualcomm Innovation Center are provided under the following license:
 *
 * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 * 
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.​
 * 
 */
#ifndef IPA_IPV6CT_H
#define IPA_IPV6CT_H

#include <stdint.h>
#include <stdbool.h>
#include <linux/msm_ipa.h>

/**
 * enum ipa_ipv6_ct_direction_settings_type - direction filter settings
 *
 * IPA_IPV6CT_DIRECTION_DENY_ALL  - deny inbound and outbound
 * IPA_IPV6CT_DIRECTION_ALLOW_OUT - allow outbound and deny inbound
 * IPA_IPV6CT_DIRECTION_ALLOW_IN  - allow inbound and deny outbound
 * IPA_IPV6CT_DIRECTION_ALLOW_ALL - allow inbound and outbound
 */
typedef enum
{
	IPA_IPV6CT_DIRECTION_DENY_ALL  = 0,
	IPA_IPV6CT_DIRECTION_ALLOW_OUT = 1,
	IPA_IPV6CT_DIRECTION_ALLOW_IN  = 2,
	IPA_IPV6CT_DIRECTION_ALLOW_ALL = 3
} ipa_ipv6_ct_direction_settings_type;

/**
 * struct ipa_ipv6ct_rule_v2 - To hold IPv6CT rule starting IPAv7
 * @src_ipv6_lsb: source IPv6 address LSB
 * @src_ipv6_msb: source IPv6 address MSB
 * @dest_ipv6_lsb: destination IPv6 address LSB
 * @dest_ipv6_msb: destination IPv6 address MSB
 * @direction_settings: direction filter settings (inbound/outbound) (see ipa_ipv6_ct_direction_settings_type)
 * @src_port: source port
 * @dest_port: destination port
 * @protocol: protocol of rule (tcp/udp)
 * @uc_activation_index: index pointing to uc activation table
 * @s: bit indication to use the system or local (1 or 0) addr for above table
 * @ucp: enable uc processing
 * @out_redirect: Out direction FIN/RST
 * @in_redirect: In direction FIN/RST
 * @all_pkts_stats_cnt_index: All packets statistics count index
 * @non_frag_stats_cnt_index: Non frag statistics count index
 * @sw_prod_classification_cookie: Wifi SW producer classification cookie
 */
typedef struct {
	uint64_t src_ipv6_lsb;
	uint64_t src_ipv6_msb;
	uint64_t dest_ipv6_lsb;
	uint64_t dest_ipv6_msb;
	ipa_ipv6_ct_direction_settings_type  direction_settings;
	bool  ucp;
	bool s;
	uint16_t uc_activation_index;
	uint16_t src_port;
	uint16_t dest_port;
	uint8_t  protocol;

    /* IPAv7 Fields*/
	bool out_redirect;
	bool in_redirect;
	uint16_t all_pkts_stats_cnt_index;
	uint16_t non_frag_stats_cnt_index;
	uint64_t sw_prod_classification_cookie;

} ipa_ipv6ct_rule_v2;

/**
 * struct ipa_ipv6ct_rule - To hold IPv6CT rule
 * @src_ipv6_lsb: source IPv6 address LSB
 * @src_ipv6_msb: source IPv6 address MSB
 * @dest_ipv6_lsb: destination IPv6 address LSB
 * @dest_ipv6_msb: destination IPv6 address MSB
 * @direction_settings: direction filter settings (inbound/outbound) (see ipa_ipv6_ct_direction_settings_type)
 * @src_port: source port
 * @dest_port: destination port
 * @protocol: protocol of rule (tcp/udp)
 * @uc_activation_index: index pointing to uc activation table
 * @s: bit indication to use the system or local (1 or 0) addr for above table
 * @ucp: enable uc processing
 */
typedef struct {
	uint64_t src_ipv6_lsb;
	uint64_t src_ipv6_msb;
	uint64_t dest_ipv6_lsb;
	uint64_t dest_ipv6_msb;
	ipa_ipv6_ct_direction_settings_type  direction_settings;
	bool  ucp;
	bool s;
	uint16_t uc_activation_index;
	uint16_t src_port;
	uint16_t dest_port;
	uint8_t  protocol;
} ipa_ipv6ct_rule;

#define IPA_BASE_TABLE_PERCENTAGE       .8
#define IPA_EXPANSION_TABLE_PERCENTAGE  .2

#define IPA_BASE_TABLE_PCNT_4SRAM      1.00
#define IPA_EXPANSION_TABLE_PCNT_4SRAM 0.43

static inline const char *ipa3_ct_mem_in_as_str(
	enum ipa3_nat_mem_in nmi)
{
	switch (nmi) {
	case IPA_NAT_MEM_IN_DDR:
		return "IPA_NAT_MEM_IN_DDR";
	case IPA_NAT_MEM_IN_SRAM:
		return "IPA_NAT_MEM_IN_SRAM";
	default:
		break;
	}
	return "???";
}

/**
 * ipa_ct_add_ipv6_tbl() - create ipv6 ct table
 * @number_of_entries: [in]  number of nat entries
 * @mem_type_ptr: [in] type of memory table is to reside in
 * @tbl_hdl: [out] Handle of new ipv6 ct table
 *
 * To create new ipv6 ct table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_add_ipv6_tbl(uint16_t number_of_entries, const char *mem_type_ptr, uint32_t* tbl_hdl);

/**
 * ipa_ct_del_ipv6_tbl() - delete ipv6 table
 * @tbl_hdl: [in] Handle of ipv6 ct table
 *
 * To delete given ipv6 ct table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_del_ipv6_tbl(uint32_t tbl_hdl);

/**
 * ipa_ct_add_ipv6_rule_v2() - to insert new ipv6 rule
 * @tbl_hdl: [in] handle of ipv4 nat table
 * @clnt_rule: [in]  Pointer to new rule
 * @rule_hdl: [out] Return the handle to rule
 *
 * To insert new ipv6 ct rule into ipv6 ct table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_add_ipv6_rule_v2(uint32_t tbl_hdl, const ipa_ipv6ct_rule_v2 *clnt_rule, uint32_t *rule_hdl);

/**
 * ipa_ct_add_ipv6_rule() - to insert new ipv6 rule
 * @tbl_hdl: [in] handle of ipv4 nat table
 * @clnt_rule: [in]  Pointer to new rule
 * @rule_hdl: [out] Return the handle to rule
 *
 * To insert new ipv6 ct rule into ipv6 ct table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_add_ipv6_rule(uint32_t tbl_hdl, const ipa_ipv6ct_rule *clnt_rule, uint32_t *rule_hdl);

/**
 * ipa_ct_del_ipv6_rule() - to delete ipv6 ct rule
 * @tbl_hdl: [in] handle of ipv6 ct table
 * @rule_hdl: [in] ipv6 ct rule handle
 *
 * To insert new ipv6 ct rule into ipv6 ct table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_del_ipv6_rule(	uint32_t tbl_hdl, 	uint32_t rule_hdl);

/**
 * ipa_ct_query_timestamp() - to query timestamp
 * @tbl_hdl: [in] handle of ipv6 ct table
 * @rule_hdl: [in] ipv6 ct rule handle
 * @time_stamp: [out] time stamp of rule
 *
 * To retrieve the timestamp that lastly the
 * ct rule was accessed
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_query_timestamp(uint32_t tbl_hdl, uint32_t rule_hdl, uint32_t* time_stamp);

int ipa_ipv6ct_post_init_cmd_int(uint32_t tbl_hdl);

/**
 * ipa_ipv6ct_add_tbl() - create IPv6CT table
 * @number_of_entries: [in] number of IPv6CT entries
 * @nmi: [in] where the table is located
 * @table_handle: [out] handle of new IPv6CT table
 *
 * To create new IPv6CT table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_add_tbl(uint16_t number_of_entries, enum ipa3_nat_mem_in nmi, uint32_t* table_handle);

/**
 * ipa_ipv6ct_del_tbl() - delete IPv6CT table
 * @table_handle: [in] Handle of IPv6CT table
 *
 * To delete given IPv6CT table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_del_tbl(uint32_t table_handle);

/**
 * ipa_ipv6ct_add_rule_v2() - to insert new IPv6CT rule
 * @table_handle: [in] handle of IPv6CT table
 * @user_rule: [in] Pointer to new rule
 * @rule_handle: [out] Return the handle to rule
 *
 * To insert new rule into a IPv6CT table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_add_rule_v2(uint32_t table_handle, const ipa_ipv6ct_rule_v2* user_rule, uint32_t* rule_handle);

/**
 * ipa_ipv6ct_add_rule() - to insert new IPv6CT rule
 * @table_handle: [in] handle of IPv6CT table
 * @user_rule: [in] Pointer to new rule
 * @rule_handle: [out] Return the handle to rule
 *
 * To insert new rule into a IPv6CT table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_add_rule(uint32_t table_handle, const ipa_ipv6ct_rule* user_rule, uint32_t* rule_handle);

/**
 * ipa_ipv6ct_del_rule_v2() - to delete IPv6CT rule
 * @table_handle: [in] handle of IPv6CT table
 * @rule_handle: [in] IPv6CT rule handle
 *
 * To delete a rule from a IPv6CT table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_del_rule_v2(uint32_t table_handle, uint32_t rule_handle);

/**
 * ipa_ipv6ct_del_rule() - to delete IPv6CT rule
 * @table_handle: [in] handle of IPv6CT table
 * @rule_handle: [in] IPv6CT rule handle
 *
 * To delete a rule from a IPv6CT table
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_del_rule(uint32_t table_handle, uint32_t rule_handle);

/**
 * ipa_ipv6ct_query_timestamp_v2() - to query timestamp
 * @table_handle: [in] handle of IPv6CT table
 * @rule_handle: [in] IPv6CT rule handle
 * @time_stamp: [out] time stamp of rule
 *
 * To retrieve the timestamp that lastly the IPv6CT rule was accessed
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_query_timestamp_v2(uint32_t table_handle, uint32_t rule_handle, uint32_t* time_stamp);

/**
 * ipa_ipv6ct_query_timestamp() - to query timestamp
 * @table_handle: [in] handle of IPv6CT table
 * @rule_handle: [in] IPv6CT rule handle
 * @time_stamp: [out] time stamp of rule
 *
 * To retrieve the timestamp that lastly the IPv6CT rule was accessed
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_query_timestamp(uint32_t table_handle, uint32_t rule_handle, uint32_t* time_stamp);

/**
 * ipa_ipv6ct_timestamp_flush() - to flush timestamps
 * @table_handle: [in] handle of IPv6CT table
 *
 * To flush all CT timestamps from cache to DDR
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_timestamp_flush(uint32_t table_handle);

/**
 * ipa_ipv6ct_dump_table() - dumps IPv6CT table
 * @table_handle: [in] handle of IPv6CT table
 */
void ipa_ipv6ct_dump_table(uint32_t tbl_hdl);

/**
 * ipa_ipv6ct_add_uc_act_entry() - add uc activation entry
 * @u: [in] structure specifying the uC activation entry
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_add_uc_act_entry(union ipa_ioc_uc_activation_entry *u);

/**
 * ipa_ipv6ct_del_uc_act_entry() - del uc activation entry
 * @index: [in] index of the uc activation entry to be removed
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ipv6ct_del_uc_act_entry(uint16_t idx);

/**
 * ipa_ct_timestamp_flush() - to query timestamp
 * @tbl_hdl: [in] handle of ipv6 ct table
 *
 * To flush all timestamps from CT cache to DDR
 *
 * Returns:	0  On Success, negative on failure
 */
int ipa_ct_timestamp_flush(uint32_t tbl_hdl);

#endif
