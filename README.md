# Piezoelectric Crosswalk: can footsteps power a traffic light?

A research project and working scale model that asks whether a busy Barcelona crosswalk could power its own
traffic lights and street lamp with piezoelectric tiles. The answer the numbers gave was **no**, and this
repository shows how we got there.

High-school research project (*Treball de Recerca*, 2n de Batxillerat) by **Miquel Berenguer** and **Jordi Rosell**,
Sagrat Cor Diputació, Barcelona. Tutor: Cristian Esplugas.

![The finished scale model](assets/model_overview.jpg)

## The question

Piezoelectric materials make a small electric charge when they are squeezed. Commercial tiles (Pavegen) turn each
footstep into about **3 J**. We took a standard crossing in Barcelona's Eixample (14 × 5 m, two LED traffic lights
and one 17 W street lamp) and asked how many people would have to cross it to cover its own consumption.

## The numbers

| Step | Result |
|---|---|
| Yearly consumption of the crossing (lights 24 h/day, lamp 12 h/day) | **≈ 113 kWh = 406.8 MJ** |
| Tiled strip on the pavement | 3 m long, so with a 70 cm average stride that is **4 steps ≈ 12 J per person** |
| People needed per year | **≈ 34 million** |
| People needed per day | **≈ 93,000** |
| Busiest crossing in Barcelona (Portal de l'Àngel / Fontanella) | ≈ 18,000 per day |
| Installation budget | ≈ €41,500 |
| Electricity saved per year (113 kWh × €0.30) | ≈ €34 |
| Payback time | **≈ 1,220 years** |

**Conclusion:** even the busiest crossing in the city gets about a fifth of the foot traffic needed, and the
installation would never pay for itself. Piezoelectric paving works as a demonstration, like the dance floors at
some clubs and concerts, but with today's technology it is not a practical way to power street infrastructure.

## The scale model

To show how the system would behave, we built a working model of the crossing.

![Electronics of the model](assets/model_electronics.jpg)

- **8 piezoelectric discs** under an acrylic plate: the pavement people step on.
- **3.7 V lithium battery**: the energy the tiles have collected.
- **9 V battery**: stands in for Barcelona's electricity grid.
- **Arduino Uno** reads the lithium battery's voltage, shows the charge on a **16×2 LCD** and a 3-LED charge
  meter, and drives the traffic light.
- **Relay** controlled through a transistor: it switches the traffic light between the two power sources.

### Control logic

1. While the lithium battery has enough charge, the traffic light runs on piezoelectric energy.
2. If the charge drops **below 40 %**, the relay switches the traffic light to the grid (the 9 V battery).
3. Once the charge is back **above 50 %**, it switches back to piezoelectric power.
4. The light cycles red 10 s → amber 5 s → green 5 s.

The code is in [`src/Main_Control.ino`](src/Main_Control.ino).

## How it was built

| Hand sketch | Plan of the model |
|---|---|
| ![Sketch](assets/sketch.png) | ![Blueprint](assets/blueprint.png) |

| First traffic-light circuit | Battery charge meter |
|---|---|
| ![Arduino traffic light](assets/arduino_traffic_light.png) | ![Load monitor](assets/load_monitor.png) |

Plan of the real installation, with the piezoelectric strip on the pavement in front of the crossing:

<img src="assets/installation_schematic.png" alt="Installation schematic" width="600">

## Repository

```
src/Main_Control.ino   Arduino code: battery reading, LCD, grid switch, traffic-light cycle
assets/                photos of the model, sketches and plans
```
