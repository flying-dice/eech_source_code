/*
 * rotor_control.h -- types, constants and collaborator declarations of the TEST-ONLY numeric control of the original rotor sound routine (EEDCS-51, D3; ENV-HOST-ROTOR-CI-1). SOURCE PREPARED: UNBUILT, UNRUN, UNREVIEWED.
 *
 * The collaborator names are the original's; the macros below give their symbols a private prefix so that nothing here can collide with the engine's. Not part of the shipping host or module.
 */

#ifndef ROTOR_CONTROL_H
#define ROTOR_CONTROL_H

#define get_local_entity_data control_get_data
#define get_local_entity_int_value control_get_int
#define get_local_entity_first_child control_first_child
#define get_local_entity_child_succ control_child_succ
#define set_local_entity_float_value control_set_float
#define pause_local_entity_sound_type control_pause_sound
#define resume_local_entity_sound_type control_resume_sound
#define get_3d_vector_magnitude control_magnitude
#define current_flight_dynamics control_current_flight_dynamics

#define TRUE 1
#define FALSE 0

#define INT_TYPE_PLAYER 1
#define INT_TYPE_ENTITY_SUB_TYPE 2
#define FLOAT_TYPE_AMPLIFICATION 0
#define FLOAT_TYPE_SOUNDPITCH 1
#define LIST_TYPE_SPECIAL_EFFECT 7
#define ENTITY_PLAYER_AI 0
#define ENTITY_PLAYER_LOCAL 1
#define ENTITY_PLAYER_REMOTE 2
#define ENTITY_TYPE_SOUND_EFFECT 32

/* the sub-types of en_sbtyp.h that the routine names (ENTITY_SUB_TYPE_EFFECT_SOUND_*) */
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_LOOPING 33
#define ENTITY_SUB_TYPE_EFFECT_SOUND_APU_TURBINE 34
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_TURBINE1 35
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_TURBINE2 36
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_SLAP 37
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_WIND_DOWN1 38
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_WIND_DOWN2 39
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_WIND_UP1 40
#define ENTITY_SUB_TYPE_EFFECT_SOUND_ROTOR_WIND_UP2 41

#define HELICOPTER_ROTOR_SOUNDS_LOOPING_MAX_RPM_VALUE	45
#define HELICOPTER_ROTOR_SOUNDS_LOOPING_MIN_RPM_VALUE	30

/* the same macro as the original's (modules/system/ or the env_ref kernel) */
#define bound(VALUE,LOWER,UPPER) ( ( VALUE ) < ( LOWER ) ? ( LOWER ) : ( ( VALUE ) > ( UPPER ) ? ( UPPER ) : ( VALUE ) ) )
#define ASSERT(CONDITION)
#define get_current_flight_dynamics() (current_flight_dynamics)

#define CONTROL_COHORT 29
#define CONTROL_SUB_TYPES 64
#define CONTROL_STAGES 16

typedef struct vec3d
{
	float x, y, z;
} vec3d;

typedef struct control_float
{
	float value;
} control_float;

typedef struct dynamics_type
{
	vec3d model_acceleration_vector;
	control_float left_engine_n1_rpm, right_engine_n1_rpm, apu_rpm;
} dynamics_type;

typedef struct helicopter
{
	float main_rotor_rpm;
} helicopter;

typedef struct entity
{
	int type;
	int sub_type;
	int player;
	struct entity *next;
	helicopter data;
} entity;

extern dynamics_type *current_flight_dynamics;

void control_reset (void);
void control_copy_words (const float *from, unsigned int *to, int count);
void control_written_words (unsigned int *to);
void control_stage_words (unsigned int *to);
void control_stage (int tag, float value);

void *get_local_entity_data (entity *en);
int get_local_entity_int_value (entity *en, int what);
entity *get_local_entity_first_child (entity *en, int list);
entity *get_local_entity_child_succ (entity *en, int list);
void set_local_entity_float_value (entity *en, int what, float value);
int pause_local_entity_sound_type (entity *en, int sub_type, float delay);
int resume_local_entity_sound_type (entity *en, int sub_type);
float get_3d_vector_magnitude (const vec3d *vector);

#endif
