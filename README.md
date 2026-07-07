# Arduino-Control-System
GA2 Project Report: First-Order Active Low-Pass Filter
Iviwe Nomzaza
230452795
Student Parameters:
R = 210 kOhm
C = 0.33 μF
%OS = 10%
<img width="1200" height="1600" alt="image" src="https://github.com/user-attachments/assets/362260b7-ae9c-43e8-bd81-74d3d4376041" />

Section 1 – Mathematical and Scientific Terms
1.1 Main Quantities and Variables
The primary quantities used in this assignment are:
t (tau): Time constant of the first-order RC low-pass filter, measured in seconds (s). It represents the time required for the system response to reach approximately 63.2% of its final value.


Kp: Proportional gain of the PI controller, a dimensionless constant that determines the controller's immediate response to error.


Ki: Integral gain of the PI controller, measured in s^-1, which determines how the controller responds to accumulated error over time.


%OS (Percent Overshoot): The maximum percentage by which the system response exceeds the final steady-state value, expressed as a percentage.


S : Damping ratio, a dimensionless parameter that characterizes the rate of decay of oscillations in the system response.


wn (omega_n): Natural frequency in rad/s, representing the frequency of oscillation of the undamped system.


Ts: Settling time in seconds, the time required for the system response to reach and remain within ±2% of the final value.


1.2 Correct Terms and Symbols
Transfer function notation: G(s) for plant, C(s) for controller, T(s) for closed-loop system
Laplace variable: s (complex frequency)
Sampling period: Ts = 0.01 s = 10 ms
Controller: PI control (Kp, Ki only -- no derivative term)
Setpoint: reference voltage of 1.0 V

Section 2 – Theory in Engineering Problems
2.1 Type of System Controlled
The system under control is a first-order active low-pass filter implemented using an op amp configuration with resistor capacitor circuit. This is a continuous-time, linear time-invariant  system that exhibits exponential response characteristics. The filter attenuates high-frequency signals while allowing low-frequency signals to pass, with a single dominant pole determining its dynamic behavior.
2.2 System Model and Circuit Values

SIMULIDE CIRCUIT 
The transfer function of a first-order active low-pass filter is:
G(s) = K / (ts + 1)
For unity gain configuration, K = 1, giving:
G(s) = 1 / (0.0693s + 1)
Where the time constant is calculated as:
t = R x C = (210 × 10^3 ohms) x (0.33 × 10^-6 Farads) = 0.0693 s
Circuit Values:
Resistance: R = 210 kw
Capacitance: C = 0.33 μF
Time constant: t = 0.0693 s
DC gain: K = 1 (unity gain)
2.3 Why PI Controller is Suitable
A Proportional-Integral controller is highly suitable for this application for several reasons, namely ,the PI controller effectively eliminates steady-state error through its integral action, ensuring the output precisely reaches the 1.0 V setpoint. Its proportional component provides a quick response to errors, improving rise time and reducing the sluggishness common in simpler systems. Unlike PID controllers, the PI controller doesn’t include derivative action, which helps avoid amplifying measurement noise, a key advantage when working with analog voltage signals from an Arduino. With proper tuning, the controller can maintain the desired 10% overshoot while achieving a reasonable settling time. Additionally, the PI controller’s digital implementation is straightforward, using discrete-time integration that requires minimal computational resources.


Section 3 – Mathematical Methods
3.1 Calculation of tau
The time constant for an RC circuit is the product of resistance and capacitance:
t = R × C
Substituting the given values:
t = 210 × 10^3 w × 0.33 × 10^-6 F
t = 210,000 × 0.00000033
t = 0.0693 s
Result: t = 0.0693 s
3.2 Design Process for Kp and Ki
Step 1: Calculate Required Damping Ratio
The relationship between percent overshoot and damping ratio is:
%OS = exp(-Sπ / sqrt(1-S^2)) × 100%
For %OS = 10%:
0.10 = exp(-Sπ / sqrt(1-S^2))
Taking natural logarithm of both sides:
lin(0.10) = -Sπ / sqrt(1-S^2)
-2.3026 = -Sπ / sqrt(1-S^2)
Squaring both sides and rearranging:
(-2.3026)^2 = (Sπ)^2 / (1-S^2)
5.302 = (Sπ)^2 / (1-S^2)
5.302(1-S^2) = (Sπ)^2
5.302 - 5.302S^2 = 9.8696S^2
5.302 = 15.1716S^2
S^2 = 5.302 / 15.1716 = 0.3495
S = sqrt(0.3495) = 0.591
Result: S = 0.591
Step 2: Determine Natural Frequency
For a settling time target of approximately 0.20 s (within 2% band):
Ts = 4 / (Swn)
Solving for wn:
wn = 4 / (STs)
wn = 4 / (0.591 × 0.20)
wn = 4 / 0.1182
wn = 33.84 rad/s
Result: wn = 33.84 rad/s
Step 3: Calculate PI Gains
For a first-order plant G(s) = 1/(ts+1) with PI controller C(s) = Kp + Ki/s, the closed-loop characteristic equation is:
ts^2 + (1 + Kp)s + Ki = 0
Dividing by t:
s^2 + ((1 + Kp)/t)s + (Ki/t) = 0
Comparing with standard second-order form:
s^2 + 2Swn×s + wn^2 = 0
We can equate coefficients:
Ki/t = wn^2
Therefore:
Ki = t × wn^2
Ki = 0.0693 × (33.84)^2
Ki = 0.0693 × 1145.14
Ki = 79.358
And:
(1 + Kp)/t = 2Swn
Therefore:
1 + Kp = 2Swn × t
Kp = 2Swn × t - 1
Kp = 2 × 0.591 × 33.84 × 0.0693 - 1
Kp = 2.768 - 1
Kp = 1.768
3.3 Final Values of Kp and Ki
After calculation and rounding to three decimal places:
Kp = 1.768
Ki = 79.358
The gains above produced an overshoot of 15% not meeting the requirement. 
JUSTIFYING THE CHANGE.
Thereafter they were adjusted to the following:
Kp = 3
Ki = 95


Section 4 – Calculations
4.1 MATLAB Code for Determining Kp and Ki
% System Parameters
R = 210e3;              % Resistance: 210 kOhms
C = 0.33e-6;            % Capacitance: 0.33 uF
tau = R * C;            % Time constant
OS_percent = 10;        % Desired overshoot: 10%

% Calculate damping ratio from overshoot
S= sqrt((log(OS_percent/100))^2 / (pi^2 + (log(OS_percent/100))^2));

% Design for settling time of 0.2s
ts_target = 0.2;
wn = 4 / (S * ts_target);

% Calculate PI controller gains
Ki = wn^2 * tau;
Kp = 2 * S* wn * tau - 1;

% Display results
fprintf('Kp = %.3f\n', Kp);
fprintf('Ki = %.3f\n', Ki);

4.2 Arduino Code Excerpt with Kp and Ki Inserted


// PI Controller Gains (adjusted values)
const float Kp = 3;      // Proportional gain
const float Ki = 95;     // Integral gain

// System parameters
const float Ts = 0.01;       // Sampling time: 10 ms
const float setpoint = 1.0;  // Target voltage: 1.0 V

Section 5 – Interpretation of Data
5.1 Step Response Plots / Screenshots

MATLAB STEP RESPONSE




MATLAB COMMAND WINDOW 


SIMULIDE STEP 
5.2 Measured Overshoot, Settling Time, Final Value
simulation results:
Overshoot%: Given Target Value 10.0%, Achieved Value 8.99%,
Settling Time: Given Target Value 0.20 s, Achieved Value 0.136 s
Peak Value: Given Target Value 1.10 V, Achieved Value 1.090 V


Additional metrics
Rise Time Achieved Value 0.0315 s 
Peak Time 0.0734 s, Status
All simulated values met given specification and constraints.

Key Observations:
Overshoot Performance: The achieved overshoot of 8.99% is very close to the target of 10%, representing only a 1.01% deviation. This excellent agreement validates the damping ratio calculation and PI gain design methodology.

 Calculation:
 Overshoot% = ((Peak - Final) / Final) × 100% Overshoot%
 = ((1.090 - 1.0) / 1.0) × 100% = 9.0%


Settling Time: The settling time of 0.136 s is faster than the design target of 0.20 s, indicating a more responsive system than anticipated. This is advantageous for practical applications.


Peak Response: The peak value of 1.090 V occurs at 0.0734 s, confirming the overshoot calculation.


Rise Time: The rise time of 0.0315 s (31.5 ms) demonstrates rapid initial response, approximately 0.45t, which is typical for well-tuned PI control.


5.4 Performance Discussion

The 8.99% overshoot demonstrates precise control of transient response, critical for applications requiring controlled settling behavior without excessive oscillation.


The 0.136 s settling time significantly improves upon the natural system response, which would require approximately 4t = 0.277 s to settle without control. This represents a 51% improvement in settling speed.
The integral action of the PI controller ensures the output precisely reaches 1.0 V, essential for voltage regulation applications. Without PI control, a proportional-only controller would leave steady-state error.
The damping ratio of 0.591 provides adequate phase margin  ensuring stability against parameter variations and modeling uncertainties.


Practical constraints and potential obstacles :


PWM Resolution: The Arduino's 8-bit PWM (256 levels) provides sufficient resolution for smooth control, with approximately 0.02 V steps across the 5 V range .
Sensor Noise: The 10-bit ADC resolution (1024 levels) gives approximately 5 mV resolution (5V/1024 = 4.88mV), which is adequate for 1 V setpoint control with 0.5% precision.




Section 6 – Reflection
6.1 Key Learning Points
This  assignment  provided valuable insights into the integration of control theory, mathematical modeling, and practical embedded systems implementation:
System Modeling: Translating physical RC circuit parameters into mathematical transfer functions reinforced the importance of first-principles analysis. The direct relationship t = RC provides an intuitive understanding of system dynamics - larger R or C values create slower systems.


Controller Design Methodology: The systematic approach from overshoot specifications to damping ratio calculation to gain determination demonstrated how theoretical control concepts translate into practical design parameters. The key steps were:


Performance Trade-offs: The design process revealed inherent trade-offs between overshoot, settling time, and robustness. Achieving 10% overshoot while maintaining fast settling required careful balance of Kp and Ki gains. Higher Kp gives faster response but more overshoot; higher Ki eliminates steady-state error but can cause instability.


Using MATLAB to verify design calculations before hardware implementation proved essential for catching errors and building confidence in the theoretical design. The stepinfo command provided quantitative performance metrics to validate against specifications.


6.2 Linking Theory to Practice
Mathematical basis the theoretical equations for damping ratio, natural frequency, and PI gains provided the foundation, but practical implementation required additional considering:
Sampling effects ,Hardware limitations ,Numerical precision (3 decimal places for gains) ,Real-world constraints (voltage limits, saturation, noise)
Control Theory Application while Classical control concepts (transfer functions, Laplace transforms, frequency domain analysis) directly informed the PI controller design, demonstrating their continued relevance in modern digital control systems. The s-domain analysis simplified complex differential equations into algebraic equations.


Engineering decisions as calculations provided Kp = 1.768 and Ki = 79.358, understanding the physical meaning of these gains enabled informed design decisions.
Validation and iteration Cycle .The iterative process of calculate ,simulate ,analyze , implement and refine mirrors real-world engineering practice, where theoretical designs must be validated against performance requirements. If simulation showed 15% overshoot instead of 10%, real world engineers would increase damping ratio and recalculate gains.


Professional Relevance:
This  assignment  simulates realistic control engineering workflows encountered in industries such as Power electronics ,Temperature control in ovens, pressure control in pneumatic systems automotive systems,Cruise control, throttle position control, active suspensionThe ability to systematically design, implement, and validate control systems is a fundamental skill for computer engineers. This  assignment  demonstrated the complete cycle from specifications through mathematical design to digital implementation.

Conclusion:
The successful design and simulation of a digital PI controller for a first-order active low-pass filter demonstrated the effective application of control theory to practical engineering problems. With adjusted gains of Kp = 3 and Ki = 95, the system achieved 8.99% overshoot (target: 10%) and 0.136 s settling time (better than 0.20 s target), meeting all design specifications.
This  assignment  reinforced the critical connection between mathematical modeling, controller design, and embedded systems implementation. The systematic methodology from RC time constant calculation through damping ratio determination to gain computation provides a repeatable framework applicable to diverse control engineering challenges.


The minor deviation between target (10%) and achieved (8.99%) overshoot demonstrates the robustness of the design approach while acknowledging real-world effects of discretization and numerical precision. Overall, the  assignment  successfully achieved its objectives and provided valuable hands-on experience bridging control theory and practical implementation.

While this assignment covered core design concepts, real implementations face additional challenges including component tolerances , temperature drift, power supply variations, EMI noise, and long-term aging effects etc



Appendix
Matlab code
% System Parameters
R = 210e3;              % Resistance: 210 kOhms
C = 0.33e-6;            % Capacitance: 0.33 uF
tau = R * C;            % Time constant
OS_percent = 10;        % Desired overshoot: 10%

% Calculate damping ratio from overshoot
S= sqrt((log(OS_percent/100))^2 / (pi^2 + (log(OS_percent/100))^2));

% Design for settling time of 0.2s
ts_target = 0.2;
wn = 4 / (S * ts_target);

% Calculate PI controller gains
Ki = wn^2 * tau;
Kp = 2 * S* wn * tau - 1;

% Display results
fprintf('Kp = %.3f\n', Kp);
fprintf('Ki = %.3f\n', Ki);
Arduino code


const float Kp = 3;    // proportional gain
const float Ki = 95;   // integral gain




const int pwmPin = 9;      // D9 PWM output
const int inPin  = A0;     // A0 sensor input
const float Ts = 0.01;     // sampling time (s)




const float setpoint = 1.0; // volts




float integral = 0.0;
unsigned long lastMillis = 0;


void setup() {
  pinMode(pwmPin, OUTPUT);
  pinMode(inPin, INPUT);
  analogWrite(pwmPin, 0);
  lastMillis = millis();
 
  Serial.begin(115200);
}


void loop() {
 
  unsigned long now = millis();
  if ((now - lastMillis) < (unsigned long)(Ts * 1000.0)) {
    return; 
  }
  lastMillis = now;


 
  int raw = analogRead(inPin);          
  float measuredV = (raw / 1023.0) * 5.0;


  float error = setpoint - measuredV;
  integral += error * Ts;                
  float u = Kp * error + Ki * integral;  


    int pwm = (int)round((u / 5.0) * 255.0);
  pwm = constrain(pwm, 0, 255);


  analogWrite(pwmPin, pwm);




  Serial.print("V= "); Serial.print(measuredV, 3);
  Serial.print("  err= "); Serial.print(error, 4);
  Serial.print("  u= "); Serial.print(u, 4);
  Serial.print("  pwm= "); Serial.println(pwm);
}




