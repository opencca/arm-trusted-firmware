#ifndef __RK3588_OPENCCA_H__
#define __RK3588_OPENCCA_H__
#include <rk3588_def.h>

/*
 * RK3588 memory layout used for OpenCCA / RME
 * -------------------------------------------
 *
 * The RK3588 can be configured with 4, 8, 16, 32 GB RAM.
 * To enforce the same memory layout across several configurations, we 
 * place RME related memory at the beginning of the first DRAM bank and below 4 GB.
 *
 * We reserve the first 512 MB of DRAM for OpenCCA/ RME. 
 * ARM_DRAM_RME_RESERVE_BASE + ARM_DRAM_RME_RESERVE_SIZE
 * 
 * As a result, Linux must not touch this region (mark as no-map)
 * This should leave us enough space for future expansion.
 *
 * The first non-secure DRAM address starts at 0x20000000 (512 MB)
 * where BL33/ U-Boot proper and Linux is placed.
 * 
 *              RK3588 DRAM Bank 0 layout:
 *  0x00000000  +----------------------------+ ARM_DRAM_RME_RESERVE_BASE
 *              | BL31 / TF-A                | ARM_DRAM_BL31_RESERVE_BASE
 *              | 128 MB                     |
 *  0x08000000  +----------------------------+ ARM_EL3_RMM_SHARED_BASE
 *              | TF-A <-> RMM shared        |
 *              | 4 KB                       |
 *  0x08001000  +----------------------------+ ARM_REALM_BASE
 *              | RMM / Realm DRAM           |
 *              | 256 MB - 4 KiB             |
 *              +----------------------------+ ARM_L0_GPT_BASE
 *              | L0 GPT                     |
 *              +----------------------------+ ARM_L1_GPT_BASE
 *              | L1 GPT                     |
 *              +----------------------------+
 *              | reserve until 512 MB       |
 *  0x20000000  +----------------------------+  RMM_NS_RAM1_BASE
 *  (at 512 MB) | NS DRAM start              |
 *              | BL33 / U-Boot/ Linux       |
 *  0xf0000000  +----------------------------+  ARM_DEVICES0_BASE
 *              | MMIO / devices             |
 * 
 */
 /*******************************************************************************
 * DRAM configuration
 ******************************************************************************/
/* XXX: Depending on the RK3588 configuration,
 *       change offsets and DRAM banks accordingly.
 *
 * - ARM_DRAM*_BASE / ARM_DRAM*_SIZE:
 *     Full physical DRAM banks present on the platform.
 *
 * - RMM_NS_DRAM*_BASE / RMM_NS_DRAM*_SIZE:
 *     Subset of DRAM managed by the RMM. The RMM creates granule entries only
 *     for memory covered by these regions.
 * 
 * Any DRAM not covered by RMM_NS_DRAM is outside of the RMM-managed address
 * space. This memory must be reserved from Linux (e.g. nomap)
 * so that Linux does not delegate granules to the RMM for addresses
 * the RMM does not manage.
 * 
 * See also
 * - u-boot/board/radxa/rock5b-rk3588/rock5b-rk3588.c
 * - trusted-firmware-a/plat/rockchip/rk3588/opencca/rk3588_opencca.c
 * - tf-rmm/configs/rk3588_defcfg.cmake
 * 
 * Defaults: We currently delegate ~16 GB of DRAM to RMM.
 * This will work on boards with 16 GB+.
 * 
*/
 #define ARM_DRAM_NUM_BANKS (2)

#define ARM_DRAM1_BASE			RK3588_16GB_DRAM1_BASE
#define ARM_DRAM1_SIZE			RK3588_16GB_DRAM1_SIZE
#define ARM_DRAM2_BASE			RK3588_16GB_DRAM2_BASE
#define ARM_DRAM2_SIZE			RK3588_16GB_DRAM2_SIZE

#define ARM_DRAM1_END			(ARM_DRAM1_BASE + ARM_DRAM1_SIZE - 1U)
#define ARM_DRAM2_END			(ARM_DRAM2_BASE + ARM_DRAM2_SIZE - 1U)					 


/*******************************************************************************
 * MMIO
 ******************************************************************************/
#define ARM_DEVICES0_BASE UL(0xf0000000)
#define ARM_DEVICES0_SIZE UL(0x10000000)

/*******************************************************************************
 * NS Memory
 ********************************************************************/
// These definitions are passed to the RMM to create the granule map.
// Only memory inhere can be used by the RMM

#define RMM_NS_DRAM_BANKS (ARM_DRAM_NUM_BANKS)

#define RMM_NS_RAM1_BASE (0x20000000) /* NS Starts at 512 MB */
#define RMM_NS_RAM1_SIZE (ARM_DEVICES0_BASE - RMM_NS_RAM1_BASE)

#define RMM_NS_RAM2_BASE ARM_DRAM2_BASE
#define RMM_NS_RAM2_SIZE ARM_DRAM2_SIZE


/*******************************************************************************
 * RME/ OpenCCA reserves
 ******************************************************************************/
#define ARM_DRAM_RME_RESERVE_BASE (0x0)
#define ARM_DRAM_RME_RESERVE_SIZE UL(0x20000000) /* 512 MB */

/*******************************************************************************
 * TF-A specific defines
 ******************************************************************************/
#define ARM_DRAM_BL31_RESERVE_BASE (ARM_DRAM_RME_RESERVE_BASE)
#define ARM_DRAM_BL31_RESERVE_SIZE UL(0x8000000) /* 128 MB*/

/*******************************************************************************
 * "RMM TF-A shared region" specific defines.
 ******************************************************************************/

#define ARM_EL3_RMM_SHARED_SIZE		(PAGE_SIZE)    /* 4KB */

#define ARM_EL3_RMM_SHARED_BASE		(ARM_DRAM_BL31_RESERVE_BASE +		\
					 ARM_DRAM_BL31_RESERVE_SIZE)

#define ARM_EL3_RMM_SHARED_END		(ARM_EL3_RMM_SHARED_BASE +	\
					 ARM_EL3_RMM_SHARED_SIZE - 1U)

/*******************************************************************************
 * RMM specific defines.
 ******************************************************************************/
#define RMM_UART_BASE 			RK_DBG_UART_BASE
#define RMM_UART_CLK_IN_HZ 	RK_DBG_UART_CLOCK
#define RMM_CONSOLE_BAUDRATE 			RK_DBG_UART_BAUDRATE
#define RMM_CONSOLE_NAME "pl011"

#define ARM_REALM_BASE		(ARM_EL3_RMM_SHARED_BASE +	ARM_EL3_RMM_SHARED_SIZE)
#define ARM_REALM_END		(ARM_REALM_BASE + ARM_REALM_SIZE - 1U)

#define ARM_REALM_SIZE		(UL(0x010000000) /* 256 MB */ \
								- ARM_EL3_RMM_SHARED_SIZE)

#define RMM_BASE			(ARM_REALM_BASE)
#define RMM_LIMIT			(RMM_BASE + ARM_REALM_SIZE)
#define RMM_SHARED_BASE			(ARM_EL3_RMM_SHARED_BASE)
#define RMM_SHARED_SIZE			(ARM_EL3_RMM_SHARED_SIZE)

/*******************************************************************************
 * L0 GPT specifics
 ******************************************************************************/
/*
 * Assumption we make about GPTs for rk3588:
 * - PPS (Protected Physical Space), GPCCR_PPS_64GB: 64 GB, 0x1000000000 bytes
 * - PGS (Physical Granule Size): 4 KB
 * - L0GPTSZ: GPCCR_L0GPTSZ_30BITS, (1GB regions, 0x40000000 bytes)
 * - RME_GPT_BITLOCK_BLOCK: 1
 * 
 * L0 table size:
 *   PPS / L0GPTSZ * 8 = 0x1000000000 / 0x40000000 * 8 = 512 bytes -> 0x1000 bytes
 *   This must be aligned to either the table size or 4096 bytes, whatever is larger.
 * 
 * L0 entries: 
 *   PPS / L0GPTSZ = 0x1000000000 / 0x40000000 = 64 entries
 *   Bitlocks at the end of L0 table, e.g.:
 * 	 gpt_bitlock_base = (bitlock_t *)(gpt_config.plat_gpt_l0_base +
 *					GPT_L0_TABLE_SIZE(gpt_config.t));
 * 
 * Bitlock size for L1:
 *   PPS / (RME_GPT_BITLOCK_BLOCK * 0x20000000 * 8) = 
 *   0x1000000000 / (1 * 0x20000000 * 8) = 0x10 bytes
 * 
 * L1 table size:
 *    ((L0GPTSZ / PGS) / 2) = 0x40000000 / 0x1000 / 2 = 0x20000 bytes
 * 
*/

#define PLAT_OPENCCA_L0GPTSZ (GPCCR_L0GPTSZ_30BITS)
#define PLAT_OPENCCA_PGS (GPCCR_PGS_4K)
#define PLAT_OPENCCA_PPS (GPCCR_PPS_64GB)
#define PLAT_OPENCCA_GPC (1)
#define PLAT_OPENCCA_GPCP (0)
#define PLAT_OPENCCA_SH GPCCR_SH_IS
#define PLAT_OPENCCA_ORGN GPCCR_ORGN_NC
#define PLAT_OPENCCA_IRGN GPCCR_IRGN_NC

#define PLAT_OPENCCA_GPTBR_EL3 (ARM_L0_GPT_BASE)

#define PLAT_OPENCCA_GPCCR_EL3 \
	((PLAT_OPENCCA_L0GPTSZ << GPCCR_L0GPTSZ_SHIFT) | \
	(PLAT_OPENCCA_GPC << GPCCR_GPC_SHIFT) | \
	(PLAT_OPENCCA_GPCP << GPCCR_GPCP_SHIFT)| \
	(PLAT_OPENCCA_PGS << GPCCR_PGS_SHIFT) | \
	(PLAT_OPENCCA_SH << GPCCR_SH_SHIFT) | \
	(PLAT_OPENCCA_ORGN << GPCCR_ORGN_SHIFT)| \
	(PLAT_OPENCCA_IRGN << GPCCR_IRGN_SHIFT)| \
	(PLAT_OPENCCA_PPS << GPCCR_PPS_SHIFT));


#define ARM_L0_GPT_SIZE			UL(0x2000) /* 8 KB */
#define ARM_L0_GPT_BASE			(ARM_REALM_BASE + ARM_REALM_SIZE) 
#define ARM_L0_GPT_LIMIT		(ARM_L0_GPT_BASE + ARM_L0_GPT_SIZE)


/*******************************************************************************
 * L1GPT specific defines.
 ******************************************************************************/
#ifndef ALIGN_UP
#define ALIGN_UP(num, align)	(((num) + ((align) - 1)) & ~((align) - 1))
#endif

#define ARM_L1_GPT_SIZE			UL(64 * 0x20000) 

/* must be aligned to its size */
#define ARM_L1_GPT_BASE			ALIGN_UP((ARM_L0_GPT_BASE + ARM_L0_GPT_SIZE), ARM_L1_GPT_SIZE)

#define ARM_L1_GPT_END			(ARM_L1_GPT_BASE +		\
					 ARM_L1_GPT_SIZE - 1U)


#if ARM_L1_GPT_END > RMM_NS_RAM1_BASE
    #error "ARM_L1_GPT_END cannot exceed the available reserve memory for RME."
	#error " Must be below RMM_NS_RAM1_BASE (0x20000000)"
#endif

/*******************************************************************************
 * RME MMU mappings for EL3, see plat/rockchip/rk3588/drivers/soc/soc.c
 ******************************************************************************/

#define ARM_MAP_L0_GPT_REGION		MAP_REGION_FLAT(ARM_L0_GPT_BASE,	\
						ARM_L0_GPT_SIZE,		\
						MT_MEMORY | MT_RW | MT_ROOT)


#define ARM_MAP_RMM_DRAM	MAP_REGION_FLAT(			\
					ARM_REALM_BASE,		\
					(ARM_REALM_SIZE),	\
					MT_MEMORY | MT_RW | MT_REALM)

#define ARM_MAP_GPT_L1_DRAM	MAP_REGION_FLAT(			\
					ARM_L1_GPT_BASE,		\
					ARM_L1_GPT_SIZE,		\
					MT_MEMORY | MT_RW | MT_ROOT)

#define ARM_MAP_EL3_RMM_SHARED_MEM					\
				MAP_REGION_FLAT(			\
					ARM_EL3_RMM_SHARED_BASE,	\
					ARM_EL3_RMM_SHARED_SIZE,	\
					MT_MEMORY | MT_RW | MT_REALM)




/*****************************************************************************
 * PAS regions used to initialize the Granule Protection Table (GPT)
 ****************************************************************************/

/* XXX: The following mappings can be improved,
 * they cover BL31 mem, RMM, devices and marking the rest as NS 
 */

#define ARM_PAS_EL3_DRAM		GPT_MAP_REGION_GRANULE(ARM_DRAM_BL31_RESERVE_BASE, \
							       ARM_DRAM_BL31_RESERVE_SIZE, \
							       GPT_GPI_ROOT)

#define ARM_PAS_REALM_SHARED_REGION		GPT_MAP_REGION_GRANULE(ARM_EL3_RMM_SHARED_BASE, \
							       ARM_EL3_RMM_SHARED_SIZE, \
							       GPT_GPI_REALM)

#define ARM_PAS_REALM			GPT_MAP_REGION_GRANULE(ARM_REALM_BASE, \
								ARM_REALM_SIZE, \
							       GPT_GPI_REALM)


#define	ARM_PAS_GPT_L0   		GPT_MAP_REGION_GRANULE(ARM_L0_GPT_BASE, \
							       ARM_L0_GPT_SIZE, \
							       GPT_GPI_ROOT)


#define	ARM_PAS_GPT_L1   		GPT_MAP_REGION_GRANULE(ARM_L1_GPT_BASE, \
							       ARM_L1_GPT_SIZE, \
							       GPT_GPI_ROOT)


#define ARM_PAS_DEV				GPT_MAP_REGION_GRANULE(ARM_DEVICES0_BASE, \
									ARM_DEVICES0_SIZE, \
									GPT_GPI_ANY)

#define	ARM_PAS_NS_RAM1			GPT_MAP_REGION_GRANULE(RMM_NS_RAM1_BASE, \
							       RMM_NS_RAM1_SIZE, \
							       GPT_GPI_NS)

#define	ARM_PAS_NS_RAM2			GPT_MAP_REGION_GRANULE(RMM_NS_RAM2_BASE, \
							       RMM_NS_RAM2_SIZE, \
							       GPT_GPI_NS)


#endif