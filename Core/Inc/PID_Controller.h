#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/* Simple PID controller handle */
typedef struct {
    float Kp;
    float Ki;
    float Kd;

    float sample_time;     /* seconds */

    float integrator;
    float prev_error;
    float prev_measurement;

    float out_min;
    float out_max;

    bool enabled;
} PID_Handle_t;

/* Initialize PID handle with gains and sample time (seconds) */
void PID_Init(PID_Handle_t *pid, float Kp, float Ki, float Kd, float sample_time);

/* Compute PID output given setpoint and measurement.
   Returns controller output (clamped to limits). */
float PID_Compute(PID_Handle_t *pid, float setpoint, float measurement);

/* Reset integrator and previous state */
void PID_Reset(PID_Handle_t *pid);

/* Set output limits (min < max) */
void PID_SetOutputLimits(PID_Handle_t *pid, float out_min, float out_max);

/* Update tunings (Kp, Ki, Kd) */
void PID_SetTunings(PID_Handle_t *pid, float Kp, float Ki, float Kd);

/* Change sample time (seconds) */
void PID_SetSampleTime(PID_Handle_t *pid, float sample_time);

/* Enable or disable controller (when disabled, PID_Compute returns 0.0f) */
void PID_SetEnabled(PID_Handle_t *pid, bool enabled);

/* Convenience: get last integrator value (for monitoring / anti-windup) */
float PID_GetIntegrator(const PID_Handle_t *pid);

#ifdef __cplusplus
}
#endif

#endif /* PID_CONTROLLER_H */