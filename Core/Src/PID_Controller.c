/*  Will Jameson
    ENGR 697
    Automated Blinds Control System
    
    Function calls every dt
    input PID info
        Gain Values
        Values for correcion
        Min-Max Limits
        
    Function calculates error
    Individually calculates gains for proportional, integral, and derivative values

*/



typedef struct  // creating a struct for the controller to manage the variables
{
    float Kp;
    float Ki;  // gain values
    float Kd;

    float setpoint;  // values for error accumulation and reference
    float integral;     
    float prev_error;

    float output_min;  // limits
    float output_max;
} PID_Controller;

float PID_Update(PID_Controller *pid, float measurement, float dt) 
{      
    // calculate error
    float error = pid->setpoint - measurement; // above setpoint is negative error, below setpoint is positive error
    // proportional term
    float P = pid->Kp*error;

    // integral term
    pid->integral += error*dt;
    float I = pid->Ki*pid->integral;

    // derivative term
    float derivative = (error - pid->prev_error)/dt;
    float D = pid->Kd * derivative;

    // output calculation is sum of PID
    float output = P + I + D;

    // Handle Integral anti-windup

    if (output > pid->output_max)
        {
            output = pid->output_max;
            pid->integral-= error*dt;
        } 
        else if (output < pid->output_min)
        {
            output = pid->output_min;
            pid->integral -= error*dt;
        }

    pid->prev_error = error;

    return output;
}
