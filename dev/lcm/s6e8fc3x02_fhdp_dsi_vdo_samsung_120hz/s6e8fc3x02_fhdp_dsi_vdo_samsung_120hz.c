/*
 * Copyright (c) 2020 MediaTek Inc.
 *
 * Use of this source code is governed by a MIT-style
 * license that can be found in the LICENSE file or at
 * https://opensource.org/licenses/MIT
 */

#define BUILD_LK
#define LOG_TAG "LCM"

#include <debug.h>
#include <gpio_api.h>
#include <mt_i2c.h>
#include <platform.h>

#include "lcm_drv.h"

#include "rt4831a_drv.h"

#ifdef BUILD_LK
#define LCM_LOGI(string, args...)  dprintf(0, "[LK/"LOG_TAG"]"string, ##args)
#define LCM_LOGD(string, args...)  dprintf(1, "[LK/"LOG_TAG"]"string, ##args)
#else
#define LCM_LOGI(fmt, args...)  pr_notice("[KERNEL/"LOG_TAG"]"fmt, ##args)
#define LCM_LOGD(fmt, args...)  pr_debug("[KERNEL/"LOG_TAG"]"fmt, ##args)
#endif

#define LCM_ID_s6e8fc3x02 (0xB3)

static const unsigned int BL_MIN_LEVEL = 20;
static LCM_UTIL_FUNCS lcm_util;

#define SET_RESET_PIN(v, fdt)    (lcm_util.set_reset_pin(v, fdt))
#define MDELAY(n)       (lcm_util.mdelay(n))
#define UDELAY(n)       (lcm_util.udelay(n))


/* --------------------------------------------------------------------------- */
/* Local Functions */
/* --------------------------------------------------------------------------- */

#define dsi_set_cmdq_V2(cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)
#define dsi_set_cmdq(pdata, queue_size, force_update) \
	lcm_util.dsi_set_cmdq(pdata, queue_size, force_update)
#define wrtie_cmd(cmd) lcm_util.dsi_write_cmd(cmd)
#define write_regs(addr, pdata, byte_nums) \
	lcm_util.dsi_write_regs(addr, pdata, byte_nums)
#define read_reg(cmd) \
	lcm_util.dsi_dcs_read_lcm_reg(cmd)
#define read_reg_v2(cmd, buffer, buffer_size) \
	lcm_util.dsi_dcs_read_lcm_reg_v2(cmd, buffer, buffer_size)

/* --------------------------------------------------------------------------- */
/* Local Constants */
/* --------------------------------------------------------------------------- */

static const unsigned char LCD_MODULE_ID = 0x01;

#define LCM_DSI_CMD_MODE                                    0
#define FRAME_WIDTH                                     (1080)
#define FRAME_HEIGHT                                    (2400)

#define PHYSICAL_WIDTH (83)
#define PHYSICAL_HEIGHT (148)

#define REGFLAG_DELAY       0xFFFC
#define REGFLAG_UDELAY  0xFFFB
#define REGFLAG_END_OF_TABLE    0xFFFD
#define REGFLAG_RESET_LOW   0xFFFE
#define REGFLAG_RESET_HIGH  0xFFFF

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

static void lcm_set_gpio_output(unsigned int GPIO, unsigned int output)
{
	mt_set_gpio_mode(GPIO, GPIO_MODE_00);
	mt_set_gpio_dir(GPIO, GPIO_DIR_OUT);
	mt_set_gpio_out(GPIO, (output>0)? GPIO_OUT_ONE: GPIO_OUT_ZERO);
}

struct LCM_setting_table {
	unsigned int cmd;
	unsigned char count;
	unsigned char para_list[128];
};

static struct LCM_setting_table init_setting[] = {
	{0x9F, 2, {0xA5, 0xA5} },
	{0xF0, 2, {0x5A, 0x5A} },
	{0xFC, 2, {0x5A, 0x5A} },
	{0x11, 0, {} },
	{REGFLAG_DELAY, 20, {} },
	{0x35, 1, {0x00} },
	{0xB2, 2, {0x01, 0x31} },
	{0xDF, 7, {0x09, 0x30, 0x95, 0x41, 0x3A, 0x41, 0x3A} },
	{0x9D, 1, {0x01} },
	{0x9E, 89,
		{0x11, 0x00, 0x00, 0x89, 0x30, 0x80, 0x09, 0x60, 0x04, 0x38,
		 0x00, 0x28, 0x02, 0x1C, 0x02, 0x1C, 0x02, 0x00, 0x02, 0x0E,
		 0x00, 0x20, 0x03, 0xDD, 0x00, 0x07, 0x00, 0x0C, 0x02, 0x77,
		 0x02, 0x8B, 0x18, 0x00, 0x10, 0xF0, 0x03, 0x0C, 0x20, 0x00,
		 0x06, 0x0B, 0x0B, 0x33, 0x0E, 0x1C, 0x2A, 0x38, 0x46, 0x54,
		 0x62, 0x69, 0x70, 0x77, 0x79, 0x7B, 0x7D, 0x7E, 0x01, 0x02,
		 0x01, 0x00, 0x09, 0x40, 0x09, 0xBE, 0x19, 0xFC, 0x19, 0xFA,
		 0x19, 0xF8, 0x1A, 0x38, 0x1A, 0x78, 0x1A, 0xB6, 0x2A, 0xF6,
		 0x2B, 0x34, 0x2B, 0x74, 0x3B, 0x74, 0x6B, 0xF4, 0x00}
	},

	// Flat Gamma Control
	{0xB0, 3, {0x00, 0x89, 0xB1} },
	{0xB1, 1, {0x2D} },

	{0x60, 1, {0x21} },
	{0xF7, 1, {0x0B} },

	// VINT Voltage control
	{0xB0, 3, {0x00, 0x11, 0xFE} },
	{0xFE, 1, {0x00} },

	// Dimming Setting
	{0xB0, 3, {0x00, 0x0D, 0xB2} },
	{0xB2, 1, {0x01} },
	{0xB0, 3, {0x00, 0x0C, 0xB2} },
	{0xB2, 1, {0x20} },

	// Max brightness (TODO)
	{0x53, 1, {0x20} },
	{0x51, 2, {0x00, 0xFF} },

	{0xF7, 1, {0x0B} },

	// Err FG Setting
	{0xED, 3, {0x01, 0xCD, 0x00} },
	{0xE1, 1, {0x83} },
	{0xB0, 3, {0x00, 0x06, 0xF4} },
	{0xF4, 1, {0x1F} },

	{REGFLAG_DELAY, 100, {} },
	{0x29, 0, {} },

	{0xF0, 2, {0xA5, 0xA5} },
	{0xFC, 2, {0xA5, 0xA5} },
	{REGFLAG_END_OF_TABLE, 0x00, {} }
};


#ifdef LCM_SET_DISPLAY_ON_DELAY
/* to reduce init time, we move 120ms delay to lcm_set_display_on() !! */
static struct LCM_setting_table set_display_on[] = {
	{0x29, 0, {} },
};
#endif

static struct LCM_setting_table bl_level[] = {
	{0x51, 2, {0x03, 0xFF} },
	{REGFLAG_END_OF_TABLE, 0x00, {} }
};

static void push_table(struct LCM_setting_table *table,
		       unsigned int count, unsigned char force_update)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		unsigned int cmd;

		cmd = table[i].cmd;
		switch (cmd) {
			case REGFLAG_DELAY:
				if (table[i].count <= 10)
					MDELAY(table[i].count);
			else
				MDELAY(table[i].count);
			break;

			case REGFLAG_UDELAY:
				UDELAY(table[i].count);
				break;

			case REGFLAG_END_OF_TABLE:
				break;

			default:
				dsi_set_cmdq_V2(cmd, table[i].count,
						table[i].para_list, force_update);
		}
	}
}

/* --------------------------------------------------------------------------- */
/* LCM Driver Implementations */
/* --------------------------------------------------------------------------- */

static void lcm_set_util_funcs(const LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(LCM_UTIL_FUNCS));
}


static void lcm_get_params(LCM_PARAMS *params)
{
	memset(params, 0, sizeof(LCM_PARAMS));

	params->type = LCM_TYPE_DSI;

	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;
	params->physical_width = PHYSICAL_WIDTH;
	params->physical_height = PHYSICAL_HEIGHT;
	params->dsi.mode = BURST_VDO_MODE;
	params->dsi.switch_mode = CMD_MODE;
	params->dsi.switch_mode_enable = 0;

	/* DSI */
	/* Command mode setting */
	params->dsi.LANE_NUM = LCM_FOUR_LANE;
	/* The following defined the fomat for data coming from LCD engine. */
	params->dsi.data_format.color_order = LCM_COLOR_ORDER_RGB;
	params->dsi.data_format.trans_seq = LCM_DSI_TRANS_SEQ_MSB_FIRST;
	params->dsi.data_format.padding = LCM_DSI_PADDING_ON_LSB;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;

	/* Highly depends on LCD driver capability. */
	params->dsi.packet_size = 256; // TODO: Maybe 540 ?

	/* video mode timing */
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;

	params->dsi.vertical_sync_active = 2;
	params->dsi.vertical_backporch = 10;
	params->dsi.vertical_frontporch = 20;
	params->dsi.vertical_active_line = FRAME_HEIGHT;

	params->dsi.horizontal_sync_active = 16;
	params->dsi.horizontal_backporch = 24;
	params->dsi.horizontal_frontporch = 173;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;
	params->dsi.ssc_disable = 1;
	params->dsi.noncont_clock = 1;
	params->dsi.PLL_CLOCK = 570;    /* this value must be in MTK suggested table */
	params->dsi.data_rate  = 1140;  /* this value must be in MTK suggested table */

	/* Display stream compression */
	params->dsi.dsc_enable = 1;
	params->dsi.dsc_params.ver = 17;
	params->dsi.dsc_params.slice_mode = 1;
	params->dsi.dsc_params.rgb_swap = 0;
	params->dsi.dsc_params.dsc_cfg = 34;
	params->dsi.dsc_params.rct_on = 1;
	params->dsi.dsc_params.bit_per_channel = 8;
	params->dsi.dsc_params.dsc_line_buf_depth = 9;
	params->dsi.dsc_params.bp_enable = 1;
	params->dsi.dsc_params.bit_per_pixel = 128;
	params->dsi.dsc_params.pic_height = FRAME_HEIGHT;
	params->dsi.dsc_params.pic_width = FRAME_WIDTH;
	params->dsi.dsc_params.slice_height = 40;
	params->dsi.dsc_params.slice_width = 540;
	params->dsi.dsc_params.chunk_size = 540;
	params->dsi.dsc_params.xmit_delay = 512;
	params->dsi.dsc_params.dec_delay = 526;
	params->dsi.dsc_params.scale_value = 32;
	params->dsi.dsc_params.increment_interval = 989;
	params->dsi.dsc_params.decrement_interval = 7;
	params->dsi.dsc_params.line_bpg_offset = 12;
	params->dsi.dsc_params.nfl_bpg_offset = 631;
	params->dsi.dsc_params.slice_bpg_offset = 651;
	params->dsi.dsc_params.initial_offset = 6144;
	params->dsi.dsc_params.final_offset = 4336;
	params->dsi.dsc_params.flatness_minqp = 3;
	params->dsi.dsc_params.flatness_maxqp = 12;
	params->dsi.dsc_params.rc_model_size = 8192;
	params->dsi.dsc_params.rc_edge_factor = 6;
	params->dsi.dsc_params.rc_quant_incr_limit0 = 11;
	params->dsi.dsc_params.rc_quant_incr_limit1 = 11;
	params->dsi.dsc_params.rc_tgt_offset_hi = 3;
	params->dsi.dsc_params.rc_tgt_offset_lo = 3;
	params->dsi.esd_check_enable = 0;
	params->dsi.customization_esd_check_enable = 0;
	params->dsi.lcm_esd_check_table[0].cmd = 0x0A;
	params->dsi.lcm_esd_check_table[0].count = 1;
	params->dsi.lcm_esd_check_table[0].para_list[0] = 0x9F;
	params->dsi.lcm_esd_check_table[1].cmd = 0x05;
	params->dsi.lcm_esd_check_table[1].count = 1;
	params->dsi.lcm_esd_check_table[1].para_list[0] = 0x00;
	params->dsi.lcm_esd_check_table[2].cmd = 0x0E;
	params->dsi.lcm_esd_check_table[2].count = 1;
	params->dsi.lcm_esd_check_table[2].para_list[0] = 0x80;
	params->dsi.lcm_esd_check_table[3].cmd = 0xEE;
	params->dsi.lcm_esd_check_table[3].count = 1;
	params->dsi.lcm_esd_check_table[3].para_list[0] = 0x00;
}

#ifdef LCM_SET_DISPLAY_ON_DELAY
static u32 lcm_init_time;
static int is_display_on;
#endif

static void lcm_init(void *fdt)
{
#if 0 // TODO: Idk if fdt works
	int ret = 0;

	SET_RESET_PIN(0, fdt);
	SET_RESET_PIN(1, fdt);
	MDELAY(1);
	SET_RESET_PIN(0, fdt);
	MDELAY(10);

	SET_RESET_PIN(1, fdt);
	MDELAY(10);

	push_table(init_setting,
		   sizeof(init_setting) / sizeof(struct LCM_setting_table), 1);
	#ifdef LCM_SET_DISPLAY_ON_DELAY
	lcm_init_time = current_time();
	is_display_on = 0;
	#endif
#endif

	lcm_set_gpio_output(153, GPIO_OUT_ONE); // VDDI
	lcm_set_gpio_output(154, GPIO_OUT_ONE); // VCI

	// RST
	lcm_set_gpio_output(90, GPIO_OUT_ZERO);
	MDELAY(10);
	lcm_set_gpio_output(90, GPIO_OUT_ONE);

}

#ifdef LCM_SET_DISPLAY_ON_DELAY
static int lcm_set_display_on(void)
{
	u32 timeout, i = 0;

	if (is_display_on)
		return 0;

	/* we need to wait 120ms after lcm init to set display on */
	timeout = 120;

	while ((current_time() - lcm_init_time) <= timeout) {
		i++;
		MDELAY(1);
		if (i % 1000 == 0) {
			LCM_LOGI("s6e8fc3x02B %s error: i=%u,lcm_init_time=%u,cur_time=%u\n", __func__, i,
				 lcm_init_time, current_time());
		}
	}

	push_table(set_display_on,
		   sizeof(set_display_on) / sizeof(struct LCM_setting_table), 1);

	is_display_on = 1;
	return 0;
}
#endif

static void lcm_setbacklight_cmdq(void *handle, unsigned int level)
{
	LCM_LOGI("%s,s6e8fc3x02 backlight: level = %d\n", __func__, level);

	bl_level[0].para_list[0] = (level >> 8) & 0x0F;
	bl_level[0].para_list[1] = level & 0xFF;

	push_table(bl_level, sizeof(bl_level) / sizeof(struct LCM_setting_table), 1);
}

static void lcm_setbacklight(unsigned int level)
{
	LCM_LOGI("%s,s6e8fc3x02 backlight: level = %d\n", __func__, level);

	bl_level[0].para_list[0] = (level >> 8) & 0x0F;
	bl_level[0].para_list[1] = level & 0xFF;

	push_table(bl_level, sizeof(bl_level) / sizeof(struct LCM_setting_table), 1);
}

/* Stubs */
static void lcm_init_power(void)
{
	return;
}

static void lcm_suspend_power(void)
{
	return;
}

static void lcm_resume_power(void)
{
	return;
}

static void lcm_suspend(void)
{
	return;
}

static void lcm_resume(void)
{
	return;
}

static void lcm_update(unsigned int x, unsigned int y, unsigned int width, unsigned int height)
{
	// TODO: Maybe?
	return;
}

static unsigned int lcm_compare_id(void)
{
	return 1;
}

static unsigned int lcm_esd_check(void)
{
	return FALSE;
}

static unsigned int lcm_ata_check(unsigned char *buffer)
{
	return 0;
}

static void *lcm_switch_mode(int mode)
{
	return NULL;
}

LCM_DRIVER s6e8fc3x02_fhdp_dsi_vdo_samsung_120hz_lcm_drv = {
	.name = "s6e8fc3x02_fhdp_dsi_vdo_samsung_120hz_lcm_drv",
	.set_util_funcs = lcm_set_util_funcs,
	.get_params = lcm_get_params,
	.init = lcm_init,
	.suspend = lcm_suspend,
	.resume = lcm_resume,
	.compare_id = lcm_compare_id,
	.init_power = lcm_init_power,
	.resume_power = lcm_resume_power,
	.suspend_power = lcm_suspend_power,
	.esd_check = lcm_esd_check,
	.set_backlight = lcm_setbacklight,
	.ata_check = lcm_ata_check,
	.update = lcm_update,
	.switch_mode = lcm_switch_mode,
};
