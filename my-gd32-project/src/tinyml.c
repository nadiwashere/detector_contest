
#include "tinyml.h"
#include "model_params.h"

static uint32_t distance(
    uint32_t a,
    uint32_t b
)
{
    return (a > b) ? (a - b) : (b - a);
}

uint8_t tinyml_predict(uint32_t input)
{
    uint8_t best_class = 0;
    uint32_t min_distance = UINT32_MAX;

    for (uint8_t i = 0; i < MODEL_CLASSES; i++)
    {
        uint32_t d = distance(
            input,
            MODEL_CENTROIDS[i]
        );

        if (d < min_distance)
        {
            min_distance = d;
            best_class = i;
        }
    }

    return best_class;
}