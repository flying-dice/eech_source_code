/*
 * rotor_control.c -- the TEST-ONLY numeric CONTROL of the original rotor sound routine (EEDCS-51, D3; ENV-HOST-ROTOR-CI-1). SOURCE PREPARED: UNBUILT, UNRUN, UNREVIEWED.
 *
 * WHAT IT IS. The original update_local_helicopter_rotor_sounds (the statements of rotor_control_body.h, unchanged) compiled by the SAME compiler with the SAME flags for the SAME target as the host's env_ref.c kernel
 * (build.rs gives both the same settings), with its collaborators opaque (rotor_control_stubs.c). Words in, words out: no floating-point value crosses the boundary. It is a characterisation of what the original
 * expressions compute under that compiler, to be set beside the measured Windows x64 oracle and beside the kernel; it is not a second runtime or a second physical world, nothing in the shipping host or module
 * references it, and it computes no answer for any campaign.
 *
 * TWO VARIANTS, never to be confused. UNMODIFIED: STAGE is empty, so the code is the original's. STAGED: STAGE stores the value as a float through an opaque call after the assignment, which forces a spill and so
 * shows where the stored precision of each intermediate is; it is a different program.
 *
 * Nothing here says which answer is right: the measured oracle is the Windows x64 original of e54423b5c / 06de242ae, and what this control computes on another target is a measurement of that target only.
 */

#include <float.h>
#include <math.h>
#include <string.h>

#include "rotor_control.h"

#define STAGE(TAG, VALUE)

#define CONTROL_NAME control_original_unmodified
#include "rotor_control_body.h"
#undef CONTROL_NAME
#undef STAGE

#define STAGE(TAG, VALUE) control_stage (TAG, VALUE);

#define CONTROL_NAME control_original_staged
#include "rotor_control_body.h"
#undef CONTROL_NAME
#undef STAGE

static dynamics_type control_dynamics;

/* in_w = { rpm, acceleration x, y, z, left engine rpm, right engine rpm, APU rpm } as words; out_w = { amplification[6], pitch[6] } as words (looping, slap, turbine 1, turbine 2, APU, winding), the words 0xdededede
   where the original wrote nothing; stage_w = the CONTROL_STAGES staged values (STAGED variant only; 0xdededede otherwise) */
void eech_rotor_control_run (int staged, int player, int have_flight_model, const unsigned int *in_w, unsigned int *out_w, unsigned int *stage_w)
{
	entity en;

	control_reset ();

	memset (&en, 0, sizeof (en));
	memcpy (&en.data.main_rotor_rpm, &in_w[0], sizeof (float));
	memcpy (&control_dynamics.model_acceleration_vector.x, &in_w[1], sizeof (float));
	memcpy (&control_dynamics.model_acceleration_vector.y, &in_w[2], sizeof (float));
	memcpy (&control_dynamics.model_acceleration_vector.z, &in_w[3], sizeof (float));
	memcpy (&control_dynamics.left_engine_n1_rpm.value, &in_w[4], sizeof (float));
	memcpy (&control_dynamics.right_engine_n1_rpm.value, &in_w[5], sizeof (float));
	memcpy (&control_dynamics.apu_rpm.value, &in_w[6], sizeof (float));
	en.player = player;
	current_flight_dynamics = have_flight_model ? &control_dynamics : 0;

	if (staged)
	{
		control_original_staged (&en);
	}
	else
	{
		control_original_unmodified (&en);
	}

	current_flight_dynamics = 0;

	control_written_words (out_w);
	control_stage_words (stage_w);
}

#define CONTROL_STRINGIFY_(X) #X
#define CONTROL_STRINGIFY(X) CONTROL_STRINGIFY_(X)

/* what the compiler says about itself and the arithmetic it compiles this file for; the version and flags are also recorded by build.rs from the compiler it ran */
const char *eech_rotor_control_facts (void)
{
	return "__VERSION__=" __VERSION__
#ifdef __GNUC__
		" __GNUC__=" CONTROL_STRINGIFY (__GNUC__) "." CONTROL_STRINGIFY (__GNUC_MINOR__) "." CONTROL_STRINGIFY (__GNUC_PATCHLEVEL__)
#endif
#ifdef __OPTIMIZE__
		" __OPTIMIZE__=1"
#else
		" __OPTIMIZE__=0"
#endif
#ifdef __OPTIMIZE_SIZE__
		" __OPTIMIZE_SIZE__=1"
#endif
#ifdef __FAST_MATH__
		" __FAST_MATH__=1"
#else
		" __FAST_MATH__=0"
#endif
#ifdef __FLT_EVAL_METHOD__
		" __FLT_EVAL_METHOD__=" CONTROL_STRINGIFY (__FLT_EVAL_METHOD__)
#endif
#ifdef __FLT_EVAL_METHOD_TS_18661_3__
		" __FLT_EVAL_METHOD_TS_18661_3__=" CONTROL_STRINGIFY (__FLT_EVAL_METHOD_TS_18661_3__)
#endif
#ifdef FLT_EVAL_METHOD
		" FLT_EVAL_METHOD=" CONTROL_STRINGIFY (FLT_EVAL_METHOD)
#endif
#ifdef __FP_FAST_FMA
		" __FP_FAST_FMA=1"
#else
		" __FP_FAST_FMA=0"
#endif
#ifdef __FLT_ROUNDS
		" __FLT_ROUNDS=defined"
#endif
#ifdef __SSE_MATH__
		" __SSE_MATH__=1"
#else
		" __SSE_MATH__=0"
#endif
#ifdef __SSE2_MATH__
		" __SSE2_MATH__=1"
#else
		" __SSE2_MATH__=0"
#endif
#ifdef __i386__
		" __i386__=1"
#endif
#ifdef __x86_64__
		" __x86_64__=1"
#endif
#ifdef _WIN32
		" _WIN32=1"
#endif
#ifdef __MINGW32__
		" __MINGW32__=1"
#endif
#ifdef __MINGW64_VERSION_MAJOR
		" __MINGW64_VERSION_MAJOR=" CONTROL_STRINGIFY (__MINGW64_VERSION_MAJOR)
#endif
#ifdef __SIZEOF_LONG_DOUBLE__
		" sizeof(long double)=" CONTROL_STRINGIFY (__SIZEOF_LONG_DOUBLE__)
#endif
		;
}
