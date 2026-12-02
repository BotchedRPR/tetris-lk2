/*
 * Copyright (c) 2023 MediaTek Inc.
 *
 * Use of this source code is governed by a MIT-style
 * license that can be found in the LICENSE file or at
 * https://opensource.org/licenses/MIT
 */

#include <assert.h>
#include <debug.h>
#include <mtcmos.h>
#include <platform/addressmap.h>
#include <platform/reg.h>

#define POWER_ON   1
#define POWER_DOWN 0

struct mtk_infracfg_ao_regs {
    uint32_t reserved0[772];
    uint32_t mmsys_protect_en_0;
    uint32_t mmsys_protect_en_0_set;
    uint32_t mmsys_protect_en_0_clr;
    uint32_t mmsys_protect_rdy_sta_0;
    uint32_t mmsys_protect_en_1;
    uint32_t mmsys_protect_en_1_set;
    uint32_t mmsys_protect_en_1_clr;
    uint32_t mmsys_protect_rdy_sta_1;
    uint32_t reserved1[4];
    uint32_t infrasys_protect_en_0;
    uint32_t infrasys_protect_en_0_set;
    uint32_t infrasys_protect_en_0_clr;
    uint32_t infrasys_protect_rdy_sta_0;
    uint32_t infrasys_protect_en_1;
    uint32_t infrasys_protect_en_1_set;
    uint32_t infrasys_protect_en_1_clr;
    uint32_t infrasys_protect_rdy_sta_1;
    uint32_t emisys_protect_en_0;
    uint32_t emisys_protect_en_0_set;
    uint32_t emisys_protect_en_0_clr;
    uint32_t emisys_protect_rdy_sta_0;
    uint32_t reserved2[4];
    uint32_t perisys_protect_en_0;
    uint32_t perisys_protect_en_0_set;
    uint32_t perisys_protect_en_0_clr;
    uint32_t perisys_protect_rdy_sta_0;
    uint32_t reserved3[4];
    uint32_t md_mfgsys_protect_en_0;
    uint32_t md_mfgsys_protect_en_0_set;
    uint32_t md_mfgsys_protect_en_0_clr;
    uint32_t md_mfgsys_protect_rdy_sta_0;
};

static struct mtk_infracfg_ao_regs *const mtk_infracfg_ao = (void *)INFRACFG_AO_BASE;

STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, mmsys_protect_en_0) == 0x0C10);
STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, mmsys_protect_en_1) == 0x0C20);
STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, infrasys_protect_en_0) == 0x0C40);
STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, infrasys_protect_en_1) == 0x0C50);
STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, emisys_protect_en_0) == 0x0C60);
STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, perisys_protect_en_0) == 0x0C80);
STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_regs, md_mfgsys_protect_en_0) == 0x0CA0);

struct mtk_infracfg_ao_mem_regs {
    uint32_t reserved0[32];
    uint32_t md_prot_en;
    uint32_t md_prot_en_set;
    uint32_t md_prot_en_clr;
    uint32_t md_prot_rdy_sta;
};

static struct mtk_infracfg_ao_mem_regs *const mtk_nemicfg_ao_mem = (void *)INFRACFG_AO_MEM_BASE;

STATIC_ASSERT(__offsetof(struct mtk_infracfg_ao_mem_regs, md_prot_en) == 0x0080);

struct mtk_spm_regs {
    uint32_t reserved0[896];
    uint32_t md1_pwr_con;
    uint32_t conn_pwr_con;
    uint32_t reserved1[4];
    uint32_t audio_pwr_con;
    uint32_t reserved2[21];
    uint32_t disp_pwr_con;
    uint32_t reserved3[2];
    uint32_t mm_proc_pwr_con;
    uint32_t reserved4[10];
    uint32_t ssusb_pwr_con;
    uint32_t reserved5[2];
    uint32_t mfg0_pwr_con;
    uint32_t reserved6[27];
    uint32_t md_buck_iso_con;
    uint32_t reserved7[10];
    uint32_t pwr_status;
    uint32_t pwr_status_2nd;
};

static struct mtk_spm_regs *const mtk_spm = (void *)SPM_BASE;

STATIC_ASSERT(__offsetof(struct mtk_spm_regs, md1_pwr_con) == 0xE00);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, conn_pwr_con) == 0xE04);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, audio_pwr_con) == 0xE18);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, disp_pwr_con) == 0xE70);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, mm_proc_pwr_con) == 0xE7C);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, ssusb_pwr_con) == 0xEA8);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, mfg0_pwr_con) == 0xEB4);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, md_buck_iso_con) == 0xF24);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, pwr_status) == 0xF50);
STATIC_ASSERT(__offsetof(struct mtk_spm_regs, pwr_status_2nd) == 0xF54);

struct mtk_vlpcfg_regs {
    uint32_t reserved0[132];
    uint32_t vlp_topaxi_protecten;
    uint32_t vlp_topaxi_protecten_set;
    uint32_t vlp_topaxi_protecten_clr;
    uint32_t reserved1[1];
    uint32_t vlp_topaxi_protecten_sta1;
};

static struct mtk_vlpcfg_regs *const mtk_vlpcfg = (void *)VLPCFG_BASE;

STATIC_ASSERT(__offsetof(struct mtk_vlpcfg_regs, vlp_topaxi_protecten) == 0x0210);
STATIC_ASSERT(__offsetof(struct mtk_vlpcfg_regs, vlp_topaxi_protecten_sta1) == 0x0220);

enum {
    PWR_ACK_2ND   = 1U << 31,
    PWR_ACK       = 1U << 30,
    SRAM_ISOINT_B = 1U << 6,
    SRAM_CKISO    = 1U << 5,
    PWR_CLK_DIS   = 1U << 4,
    PWR_ON_2ND    = 1U << 3,
    PWR_ON        = 1U << 2,
    PWR_ISO       = 1U << 1,
    PWR_RST_B     = 1U << 0,
};

enum {
    SRAM_PDN       = 1U << 8,
    SRAM_SLP_B     = 1U << 9,
    SRAM_PDN_ACK   = 1U << 12,
    SRAM_SLP_B_ACK = 1U << 13,
};

enum {
    MD_PROT_INFRASYS_1_MASK    = (1U << 9),
    MD_PROT_INFRASYS_0_MASK    = (1U << 11),
    MD_PROT_NEMICFG_MEM_MASK   = ((1U << 6) | (1U << 7)),
    AUDIO_PROT_PERISYS_0_MASK  = (1U << 6),
    DISP_PROT_MMSYS_0_MASK     = ((1U << 0) | (1U << 1) | (1U << 18)),
    MM_PROC_PROT_VLP_STEP0     = (1U << 8),
    MM_PROC_PROT_VLP_STEP1     = ((1U << 9) | (1U << 10)),
    SSUSB_PROT_PERISYS_0_MASK  = (1U << 7),
    MFG0_PROT_MD_0_MASK        = (1U << 4),
    MFG0_PROT_INFRASYS_0_MASK  = (1U << 9),
};

enum {
    DBG_ID_MD1 = 0,
    DBG_ID_AUDIO,
    DBG_ID_DISP,
    DBG_ID_MM_PROC_SHUTDOWN,
    DBG_ID_MM_PROC_DORMANT,
    DBG_ID_SSUSB,
    DBG_ID_MFG0_SHUTDOWN,
    DBG_ID_MFG0_DORMANT,
    DBG_ID_NUM,
};

#define INCREASE_STEPS \
    do { \
        DBG_STEP++; \
        loop_cnt = 0; \
    } while (0)

static int DBG_ID;
static int DBG_STA;
static int DBG_STEP;
static unsigned int loop_cnt;

static void ram_console_update(void)
{
    static bool log_dump;

    if (loop_cnt > 100000 && !log_dump) {
        log_dump = true;
        dprintf(CRITICAL, "md1_pwr_con=%08x audio_pwr_con=%08x disp_pwr_con=%08x\n",
                read32(&mtk_spm->md1_pwr_con),
                read32(&mtk_spm->audio_pwr_con),
                read32(&mtk_spm->disp_pwr_con));
        dprintf(CRITICAL, "mm_proc_pwr_con=%08x ssusb_pwr_con=%08x mfg0_pwr_con=%08x\n",
                read32(&mtk_spm->mm_proc_pwr_con),
                read32(&mtk_spm->ssusb_pwr_con),
                read32(&mtk_spm->mfg0_pwr_con));
        dprintf(CRITICAL, "pwr_status=%08x pwr_status_2nd=%08x\n",
                read32(&mtk_spm->pwr_status),
                read32(&mtk_spm->pwr_status_2nd));
        dprintf(CRITICAL, "[clkmgr] %d MTCMOS hang at %s flow step %d\n",
                DBG_ID, DBG_STA ? "pwron" : "pdn", DBG_STEP);
    }

    if (!log_dump)
        loop_cnt++;
}

void spm_mtcmos_ctrl_md1_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MD1;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    clrbits32(&mtk_spm->md_buck_iso_con, 0x3);
    setbits32(&mtk_spm->md1_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->md1_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_nemicfg_ao_mem->md_prot_en_clr, MD_PROT_NEMICFG_MEM_MASK);
    write32(&mtk_infracfg_ao->infrasys_protect_en_0_clr, MD_PROT_INFRASYS_0_MASK);
    write32(&mtk_infracfg_ao->infrasys_protect_en_1_clr, MD_PROT_INFRASYS_1_MASK);
#endif
}

void spm_mtcmos_ctrl_md1_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MD1;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_infracfg_ao->infrasys_protect_en_1_set, MD_PROT_INFRASYS_1_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->infrasys_protect_rdy_sta_1) & MD_PROT_INFRASYS_1_MASK)
            != MD_PROT_INFRASYS_1_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_infracfg_ao->infrasys_protect_en_0_set, MD_PROT_INFRASYS_0_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->infrasys_protect_rdy_sta_0) & MD_PROT_INFRASYS_0_MASK)
            != MD_PROT_INFRASYS_0_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_nemicfg_ao_mem->md_prot_en_set, MD_PROT_NEMICFG_MEM_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_nemicfg_ao_mem->md_prot_rdy_sta) & MD_PROT_NEMICFG_MEM_MASK)
            != MD_PROT_NEMICFG_MEM_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->md1_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->md1_pwr_con) & PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->md_buck_iso_con, 0x3);
#endif
}

void spm_mtcmos_ctrl_audio_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_AUDIO;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    setbits32(&mtk_spm->audio_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->audio_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->audio_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->audio_pwr_con) & PWR_ACK_2ND) != PWR_ACK_2ND)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->audio_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->audio_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->audio_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->audio_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->audio_pwr_con) & SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_infracfg_ao->perisys_protect_en_0_clr, AUDIO_PROT_PERISYS_0_MASK);
#endif
}

void spm_mtcmos_ctrl_audio_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_AUDIO;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_infracfg_ao->perisys_protect_en_0_set, AUDIO_PROT_PERISYS_0_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->perisys_protect_rdy_sta_0) & AUDIO_PROT_PERISYS_0_MASK)
            != AUDIO_PROT_PERISYS_0_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->audio_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->audio_pwr_con) & SRAM_PDN_ACK) != SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->audio_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->audio_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->audio_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->audio_pwr_con, PWR_ON);
    clrbits32(&mtk_spm->audio_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->audio_pwr_con) & (PWR_ACK | PWR_ACK_2ND))
        ram_console_update();
    INCREASE_STEPS;
    #endif
#endif
}

void spm_mtcmos_ctrl_disp_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_DISP;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    setbits32(&mtk_spm->disp_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->disp_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->disp_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->disp_pwr_con) & PWR_ACK_2ND) != PWR_ACK_2ND)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->disp_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->disp_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->disp_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->disp_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->disp_pwr_con) & SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_infracfg_ao->mmsys_protect_en_0_clr, DISP_PROT_MMSYS_0_MASK);
#endif
}

void spm_mtcmos_ctrl_disp_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_DISP;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_infracfg_ao->mmsys_protect_en_0_set, DISP_PROT_MMSYS_0_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->mmsys_protect_rdy_sta_0) & DISP_PROT_MMSYS_0_MASK)
            != DISP_PROT_MMSYS_0_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->disp_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->disp_pwr_con) & SRAM_PDN_ACK) != SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->disp_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->disp_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->disp_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->disp_pwr_con, PWR_ON);
    clrbits32(&mtk_spm->disp_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->disp_pwr_con) & (PWR_ACK | PWR_ACK_2ND))
        ram_console_update();
    INCREASE_STEPS;
    #endif
#endif
}

void spm_mtcmos_ctrl_mm_proc_shutdown_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MM_PROC_SHUTDOWN;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mm_proc_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mm_proc_pwr_con) & PWR_ACK_2ND) != PWR_ACK_2ND)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->mm_proc_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->mm_proc_pwr_con) & SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, SRAM_ISOINT_B);
    clrbits32(&mtk_spm->mm_proc_pwr_con, SRAM_CKISO);
    write32(&mtk_vlpcfg->vlp_topaxi_protecten_clr, MM_PROC_PROT_VLP_STEP1);
    write32(&mtk_vlpcfg->vlp_topaxi_protecten_clr, MM_PROC_PROT_VLP_STEP0);
#endif
}

void spm_mtcmos_ctrl_mm_proc_shutdown_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MM_PROC_SHUTDOWN;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_vlpcfg->vlp_topaxi_protecten_set, MM_PROC_PROT_VLP_STEP0);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_vlpcfg->vlp_topaxi_protecten_sta1) & MM_PROC_PROT_VLP_STEP0)
            != MM_PROC_PROT_VLP_STEP0)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_vlpcfg->vlp_topaxi_protecten_set, MM_PROC_PROT_VLP_STEP1);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_vlpcfg->vlp_topaxi_protecten_sta1) & MM_PROC_PROT_VLP_STEP1)
            != MM_PROC_PROT_VLP_STEP1)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, SRAM_CKISO);
    clrbits32(&mtk_spm->mm_proc_pwr_con, SRAM_ISOINT_B);
    setbits32(&mtk_spm->mm_proc_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mm_proc_pwr_con) & SRAM_PDN_ACK) != SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->mm_proc_pwr_con) & (PWR_ACK | PWR_ACK_2ND))
        ram_console_update();
    INCREASE_STEPS;
    #endif
#endif
}

void spm_mtcmos_ctrl_mm_proc_dormant_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MM_PROC_DORMANT;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mm_proc_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mm_proc_pwr_con) & PWR_ACK_2ND) != PWR_ACK_2ND)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_RST_B);
    setbits32(&mtk_spm->mm_proc_pwr_con, SRAM_SLP_B);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mm_proc_pwr_con) & SRAM_SLP_B_ACK) != SRAM_SLP_B_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, SRAM_ISOINT_B);
    clrbits32(&mtk_spm->mm_proc_pwr_con, SRAM_CKISO);
    write32(&mtk_vlpcfg->vlp_topaxi_protecten_clr, MM_PROC_PROT_VLP_STEP1);
    write32(&mtk_vlpcfg->vlp_topaxi_protecten_clr, MM_PROC_PROT_VLP_STEP0);
#endif
}

void spm_mtcmos_ctrl_mm_proc_dormant_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MM_PROC_DORMANT;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_vlpcfg->vlp_topaxi_protecten_set, MM_PROC_PROT_VLP_STEP0);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_vlpcfg->vlp_topaxi_protecten_sta1) & MM_PROC_PROT_VLP_STEP0)
            != MM_PROC_PROT_VLP_STEP0)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_vlpcfg->vlp_topaxi_protecten_set, MM_PROC_PROT_VLP_STEP1);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_vlpcfg->vlp_topaxi_protecten_sta1) & MM_PROC_PROT_VLP_STEP1)
            != MM_PROC_PROT_VLP_STEP1)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, SRAM_CKISO);
    clrbits32(&mtk_spm->mm_proc_pwr_con, SRAM_ISOINT_B);
    clrbits32(&mtk_spm->mm_proc_pwr_con, SRAM_SLP_B);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->mm_proc_pwr_con) & SRAM_SLP_B_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->mm_proc_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON);
    clrbits32(&mtk_spm->mm_proc_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->mm_proc_pwr_con) & (PWR_ACK | PWR_ACK_2ND))
        ram_console_update();
    INCREASE_STEPS;
    #endif
#endif
}

void spm_mtcmos_ctrl_ssusb_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_SSUSB;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    setbits32(&mtk_spm->ssusb_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->ssusb_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->ssusb_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->ssusb_pwr_con) & PWR_ACK_2ND) != PWR_ACK_2ND)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->ssusb_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->ssusb_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->ssusb_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->ssusb_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->ssusb_pwr_con) & SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_infracfg_ao->perisys_protect_en_0_clr, SSUSB_PROT_PERISYS_0_MASK);
#endif
}

void spm_mtcmos_ctrl_ssusb_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_SSUSB;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_infracfg_ao->perisys_protect_en_0_set, SSUSB_PROT_PERISYS_0_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->perisys_protect_rdy_sta_0) & SSUSB_PROT_PERISYS_0_MASK)
            != SSUSB_PROT_PERISYS_0_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->ssusb_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->ssusb_pwr_con) & SRAM_PDN_ACK) != SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->ssusb_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->ssusb_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->ssusb_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->ssusb_pwr_con, PWR_ON);
    clrbits32(&mtk_spm->ssusb_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->ssusb_pwr_con) & (PWR_ACK | PWR_ACK_2ND))
        ram_console_update();
    INCREASE_STEPS;
    #endif
#endif
}

void spm_mtcmos_ctrl_mfg0_shutdown_enable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MFG0_SHUTDOWN;
    DBG_STA = POWER_ON;
    DBG_STEP = 0;

    setbits32(&mtk_spm->mfg0_pwr_con, PWR_ON);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mfg0_pwr_con) & PWR_ACK) != PWR_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mfg0_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mfg0_pwr_con) & PWR_ACK_2ND) != PWR_ACK_2ND)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    clrbits32(&mtk_spm->mfg0_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->mfg0_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->mfg0_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->mfg0_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->mfg0_pwr_con) & SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mfg0_pwr_con, SRAM_ISOINT_B);
    clrbits32(&mtk_spm->mfg0_pwr_con, SRAM_CKISO);
    write32(&mtk_infracfg_ao->infrasys_protect_en_0_clr, MFG0_PROT_INFRASYS_0_MASK);
    write32(&mtk_infracfg_ao->md_mfgsys_protect_en_0_clr, MFG0_PROT_MD_0_MASK);
#endif
}

void spm_mtcmos_ctrl_mfg0_shutdown_disable(void)
{
#ifndef PROJECT_TYPE_FPGA
    DBG_ID = DBG_ID_MFG0_SHUTDOWN;
    DBG_STA = POWER_DOWN;
    DBG_STEP = 0;

    write32(&mtk_infracfg_ao->md_mfgsys_protect_en_0_set, MFG0_PROT_MD_0_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->md_mfgsys_protect_rdy_sta_0) & MFG0_PROT_MD_0_MASK)
            != MFG0_PROT_MD_0_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    write32(&mtk_infracfg_ao->infrasys_protect_en_0_set, MFG0_PROT_INFRASYS_0_MASK);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_infracfg_ao->infrasys_protect_rdy_sta_0) & MFG0_PROT_INFRASYS_0_MASK)
            != MFG0_PROT_INFRASYS_0_MASK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mfg0_pwr_con, SRAM_CKISO);
    clrbits32(&mtk_spm->mfg0_pwr_con, SRAM_ISOINT_B);
    setbits32(&mtk_spm->mfg0_pwr_con, SRAM_PDN);
    #ifndef IGNORE_MTCMOS_CHECK
    while ((read32(&mtk_spm->mfg0_pwr_con) & SRAM_PDN_ACK) != SRAM_PDN_ACK)
        ram_console_update();
    INCREASE_STEPS;
    #endif
    setbits32(&mtk_spm->mfg0_pwr_con, PWR_ISO);
    setbits32(&mtk_spm->mfg0_pwr_con, PWR_CLK_DIS);
    clrbits32(&mtk_spm->mfg0_pwr_con, PWR_RST_B);
    clrbits32(&mtk_spm->mfg0_pwr_con, PWR_ON);
    clrbits32(&mtk_spm->mfg0_pwr_con, PWR_ON_2ND);
    #ifndef IGNORE_MTCMOS_CHECK
    while (read32(&mtk_spm->mfg0_pwr_con) & (PWR_ACK | PWR_ACK_2ND))
        ram_console_update();
    INCREASE_STEPS;
    #endif
#endif
}

void spm_mtcmos_ctrl_mfg0_dormant_enable(void)
{
    spm_mtcmos_ctrl_mfg0_shutdown_enable();
}

void spm_mtcmos_ctrl_mfg0_dormant_disable(void)
{
    spm_mtcmos_ctrl_mfg0_shutdown_disable();
}

void spm_mtcmos_ctrl_adsp_top_shutdown_enable(void) {}
void spm_mtcmos_ctrl_adsp_top_shutdown_disable(void) {}
void spm_mtcmos_ctrl_adsp_top_dormant_enable(void) {}
void spm_mtcmos_ctrl_adsp_top_dormant_disable(void) {}
void spm_mtcmos_ctrl_adsp_infra_enable(void) {}
void spm_mtcmos_ctrl_adsp_infra_disable(void) {}
void spm_mtcmos_ctrl_adsp_ao_enable(void) {}
void spm_mtcmos_ctrl_adsp_ao_disable(void) {}
void spm_mtcmos_ctrl_mfg1_enable(void) {}
void spm_mtcmos_ctrl_mfg1_disable(void) {}
