
from pathlib import Path

# Training dataset, milliseconds
dataset = {
    0: [80, 100, 120, 150, 200],
    1: [400, 450, 500, 550, 600],
    2: [1000, 1200, 1400, 1600, 1800]
}

# Model training
centroids = []

for label, samples in sorted(dataset.items()):
    center = sum(samples) // len(samples)
    centroids.append(center)

    print(f"Class {label}: {center} ms")

# Export model to C header
values = ", ".join(str(x) for x in centroids)

header = f"""
#ifndef MODEL_PARAMS_H
#define MODEL_PARAMS_H

#include <stdint.h>

#define MODEL_CLASSES {len(centroids)}

static const uint32_t MODEL_CENTROIDS[] = {{
    {values}
}};

#endif
"""

output = (
    Path(__file__).resolve().parent.parent
    / "inc"
    / "model_params.h"
)

output.write_text(header, encoding="utf-8")

print("Model exported:", output)