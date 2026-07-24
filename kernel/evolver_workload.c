// SPDX-License-Identifier: GPL-2.0
/*
 * Evolver's intentionally small kernel evolution surface.
 *
 * This file is compiled into a full kernel.org Linux bzImage. Pi changes the
 * generation and behavior while it may inspect and modify the rest of the
 * source tree. The immutable nucleus uses these markers only as one probation
 * assertion; they do not grant the candidate authority to promote itself.
 */
#include <linux/cpu.h>
#include <linux/init.h>
#include <linux/kernel.h>

#define EVOLVER_GENERATION 1
#define EVOLVER_BEHAVIOR 0 /* 0 = healthy, 1 = boot hang, 2 = panic */

static int __init evolver_workload_init(void)
{
	pr_err("EVOLVER_KERNEL_BOOT generation=%d behavior=%d\n",
	       EVOLVER_GENERATION, EVOLVER_BEHAVIOR);

	if (EVOLVER_BEHAVIOR == 1) {
		pr_emerg("EVOLVER_KERNEL_HANG generation=%d\n",
			 EVOLVER_GENERATION);
		for (;;)
			cpu_relax();
	}
	if (EVOLVER_BEHAVIOR == 2)
		panic("EVOLVER_KERNEL_PANIC generation=%d",
		      EVOLVER_GENERATION);

	pr_err("EVOLVER_KERNEL_READY generation=%d\n", EVOLVER_GENERATION);
	return 0;
}
early_initcall(evolver_workload_init);
