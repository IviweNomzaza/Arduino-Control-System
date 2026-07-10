# Arduino Distance Control System

A digital PI controller implementation for regulating voltage output through a first-order active low-pass filter using Arduino microcontroller hardware.

## What This Project Does

This system implements **proportional-integral (PI) control** to stabilize the output of an RC low-pass filter circuit. The Arduino reads a measured voltage via ADC, compares it against a 1.0V target setpoint, and adjusts PWM output on pin D9 to drive the system toward the target with minimal overshoot and fast settling time.

### Core Behavior

- **Input:** Analog measurement from the RC circuit (0–5V range, read via A0)
- **Processing:** PI controller calculates corrective PWM signal based on proportional and integral error terms
- **Output:** PWM duty cycle sent to pin D9 (0–255), which drives the analog plant
- **Sampling:** Control loop runs at 10 ms intervals (100 Hz)

The system achieves **8.99% overshoot** against a 10% target and **settles in 0.136 seconds**, demonstrating effective transient response and steady-state accuracy.

---

## The Hardware Circuit

The plant under control is a **first-order active low-pass filter** using an op-amp configuration:

- **Resistance:** R = 210 kΩ
- **Capacitance:** C = 0.33 μF  
- **Time constant:** τ = R × C = 0.0693 s

This RC combination produces the transfer function:

$$G(s) = \frac{1}{0.0693s + 1}$$

The filter attenuates high-frequency noise while allowing low-frequency signals (like setpoint changes) to pass through. The Arduino's PWM and ADC interfaces interact with this analog system, creating a **closed-loop digital control** over a continuous plant.

---

## The Control Algorithm

### PI Controller Design

The controller uses two tuned gains to achieve the desired performance:

- **Kp (Proportional gain):** 3  
  Reacts immediately to current error. Larger error → larger correction.

- **Ki (Integral gain):** 95  
  Accumulates error over time, eliminating steady-state offset and ensuring the output eventually reaches exactly 1.0V.

### Control Equation

At each 10 ms sampling interval:

1. Read measured voltage: `V_measured = (ADC × 5V) / 1024`
2. Calculate error: `error = 1.0V - V_measured`
3. Accumulate integral: `integral += error × 0.01s`
4. Compute control signal: `u = Kp × error + Ki × integral`
5. Convert to PWM: `pwm = (u / 5.0) × 255`, clamped to [0, 255]
6. Apply output: `analogWrite(pin9, pwm)`

The integral term grows when error persists, forcing the output higher (or lower) until error returns to zero—this is why PI control achieves zero steady-state error where proportional-only control would not.

---

## Performance Specifications

| Metric | Target | Achieved | Status |
|--------|--------|----------|--------|
| **Overshoot (%)** | 10.0 | 8.99 | ✓ Met |
| **Settling Time (s)** | 0.20 | 0.136 | ✓ Exceeded |
| **Rise Time (s)** | — | 0.0315 | — |
| **Peak Value (V)** | 1.10 | 1.090 | ✓ Precise |
| **Final Value (V)** | 1.0 | 1.0 | ✓ Zero error |

### Why These Metrics Matter

- **Low overshoot** prevents voltage spikes that could damage sensitive circuits
- **Fast settling** allows the system to respond quickly to disturbances or reference changes
- **Zero steady-state error** (achieved via integral action) ensures stable, repeatable operation
- **Damping ratio of 0.591** provides robust phase margin against component variations and modeling uncertainties

---

## Design Theory

### From Specifications to Gains

The design process translates the 10% overshoot requirement into tuned controller parameters:

1. **Percent Overshoot → Damping Ratio**
   - Given %OS = 10%, solve: `%OS = exp(−ζπ / √(1−ζ²)) × 100%`
   - Result: ζ = 0.591

2. **Settling Time → Natural Frequency**
   - Target settling time: 0.20 s
   - Formula: `ωₙ = 4 / (ζ × Tₛ) = 33.84 rad/s`

3. **Plant Parameters + Frequency Specs → Gains**
   - Match the closed-loop characteristic equation to standard second-order form
   - Calculate: `Kp = 2ζωₙτ − 1 = 1.768` → adjusted to **3** in practice
   - Calculate: `Ki = ωₙ² × τ = 79.358` → adjusted to **95** in practice

The small adjustment from calculated to practical gains accounts for **quantization effects** (PWM resolution, ADC discretization) and ensures real hardware behaves as modeled.

---

## Key Engineering Trade-Offs

### Overshoot vs. Settling Time
- Increasing ζ (more damping) reduces overshoot but slows response
- The chosen ζ = 0.591 balances both: avoids ringing while staying responsive

### ADC & PWM Resolution
- **10-bit ADC:** 1024 levels = 4.88 mV per step → ~0.5% precision at 1.0V
- **8-bit PWM:** 256 levels = 0.02V per step across 5V range → sufficient for smooth control

### Sampling Rate
- 10 ms (100 Hz) is fast enough to track the RC filter dynamics (τ = 69.3 ms)
- Faster sampling could reduce overshoot further but costs computational overhead

---

## Real-World Applicability

This control approach applies directly to industrial systems:

- **Power Electronics:** Voltage regulation in DC-DC converters
- **HVAC:** Temperature control in ovens or climate systems
- **Pneumatics:** Pressure regulation in compressor systems
- **Automotive:** Engine idle speed control, transmission pressure management

The principles—plant modeling, PID-family controller design, discretization, and robustness analysis—are fundamental to modern embedded control systems.

