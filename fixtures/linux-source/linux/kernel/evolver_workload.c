/*
 * Fast transport fixture for the Evolver Linux integration surface.
 *
 * The complete system applies the same generation/behavior change to an
 * integration file in a full kernel.org Linux source tree and asks the trusted
 * builder VM for arch/x86/boot/bzImage. This tiny file is used only to prove
 * that kernel 2 can mutate a source volume and return a bounded proposal.
 */
#define EVOLVER_GENERATION 1
#define EVOLVER_BEHAVIOR 0

int evolver_workload_generation(void)
{
    return EVOLVER_GENERATION;
}

