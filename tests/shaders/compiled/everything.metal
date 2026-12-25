#include <metal_stdlib>
using namespace metal;
struct Frame_
{
    float4x4 camera_;
    float3 eye_;
    float time_;
    float3 sun_;
    float fogStart_;
    float4 sky_;
};
struct Point_
{
    float4 screen_ [[position]];
    float3 world_ [[user(place0)]];
    float3 normal_ [[user(place1)]];
    float2 uv_ [[user(place2)]];
};
struct Surface_
{
    float4 color_;
    float roughness_;
    float glow_;
};
struct Block0
{
    float4x4 camera_;
    packed_float3 eye_;
    float time_;
    packed_float3 sun_;
    float fogStart_;
    float4 sky_;
};
struct Block1
{
    float4 tint_;
    packed_float3 shift_;
    int count_;
    float amount_;
    char space4[4];
    float2 size_;
    float4 four_;
};
struct Engine
{
    constant Block0* block0;
    constant Block1* block1;
    sampler smooth;
    texture2d<float> texture0;
};
float hashOf(int3 place)
{
    uint mixed = (uint(place.x) * 0x8da6b343u) ^ (uint(place.y) * 0xd8163841u) ^ (uint(place.z) * 0xcb1ab31fu);
    mixed = (mixed ^ (mixed >> 13u)) * 0x5bd1e995u;
    return float((mixed ^ (mixed >> 15u)) >> 8u) / 16777216.0;
}
float noise_(Engine engine, float3 place_0)
{
    float3 cell_1 = floor(place_0);
    float3 inside_2 = (place_0 - cell_1);
    float3 soft_3 = ((inside_2 * inside_2) * (3.0f - (inside_2 * 2.0f)));
    int x_4 = int(cell_1.x);
    int y_5 = int(cell_1.y);
    int z_6 = int(cell_1.z);
    float low_7 = mix(mix(hashOf(int3(x_4, y_5, z_6)), hashOf(int3((x_4 + 1), y_5, z_6)), soft_3.x), mix(hashOf(int3(x_4, (y_5 + 1), z_6)), hashOf(int3((x_4 + 1), (y_5 + 1), z_6)), soft_3.x), soft_3.y);
    float high_8 = mix(mix(hashOf(int3(x_4, y_5, (z_6 + 1))), hashOf(int3((x_4 + 1), y_5, (z_6 + 1))), soft_3.x), mix(hashOf(int3(x_4, (y_5 + 1), (z_6 + 1))), hashOf(int3((x_4 + 1), (y_5 + 1), (z_6 + 1))), soft_3.x), soft_3.y);
    return mix(low_7, high_8, soft_3.z);
}
float hills_(Engine engine, float3 place_0, int layers_1)
{
    float sum_2 = 0.0f;
    float strength_3 = 0.5f;
    float3 at_4 = place_0;
    {
        const int end5 = layers_1;
        for (int i_5 = 0; i_5 < end5; i_5++)
        {
            sum_2 = (sum_2 + (noise_(engine, at_4) * strength_3));
            at_4 = ((at_4 * 2.03f) + float3(17.1f, 3.7f, 9.2f));
            strength_3 = (strength_3 * 0.5f);
        }
    }
    return sum_2;
}
float heightAt_(Engine engine, float2 place_0)
{
    return ((hills_(engine, float3((place_0.x * 0.35f), 0.0f, (place_0.y * 0.35f)), 4) * 4.0f) - 1.5f);
}
Point_ corner_(Engine engine, int number_0)
{
    int square_1 = (number_0 / 6);
    int which_2 = (number_0 % 6);
    int right_3 = ((((which_2 == 1) || (which_2 == 2)) || (which_2 == 4)) ? 1 : 0);
    int far_4 = ((((which_2 == 2) || (which_2 == 4)) || (which_2 == 5)) ? 1 : 0);
    float2 uv_5 = (float2(float(((square_1 % 64) + right_3)), float(((square_1 / 64) + far_4))) / 64.0f);
    float2 flat_6 = ((uv_5 - float2(0.5f)) * 16.0f);
    float3 world_7 = float3(flat_6.x, heightAt_(engine, flat_6), flat_6.y);
    float step_8 = 0.05f;
    float3 slope_9 = float3((heightAt_(engine, (flat_6 - float2(step_8, 0.0f))) - heightAt_(engine, (flat_6 + float2(step_8, 0.0f)))), (step_8 * 2.0f), (heightAt_(engine, (flat_6 - float2(0.0f, step_8))) - heightAt_(engine, (flat_6 + float2(0.0f, step_8)))));
    return Point_ { (engine.block0->camera_ * float4(world_7, 1.0f)), world_7, normalize(slope_9), uv_5 };
}
float stripes_(Engine engine, float2 place_0)
{
    float sum_1 = 0.0f;
    {
        const int end2 = engine.block1->count_;
        for (int i_2 = (-2); i_2 < end2; i_2++)
        {
            if (((i_2 % 2) == 0))
            {
                continue;
            }
            {
                const int end3 = 3;
                for (int k_3 = 0; k_3 < end3; k_3++)
                {
                    sum_1 = (sum_1 + (abs(sin(((place_0.x * float(i_2)) + float(k_3)))) * 0.05f));
                }
            }
            if ((sum_1 > 0.9f))
            {
                return 0.9f;
            }
        }
    }
    return sum_1;
}
int steps_(Engine engine, float start_0)
{
    float x_1 = start_0;
    int result_2 = 0;
    while ((x_1 < 100.0f))
    {
        x_1 = ((x_1 * 1.7f) + 1.0f);
        result_2 = (result_2 + 1);
        if ((result_2 == engine.block1->count_))
        {
            break;
        }
    }
    return result_2;
}
Surface_ surface_(Engine engine, Point_ point_0)
{
    float2 cell_1 = floor((point_0.uv_ * 24.0f));
    if ((((int(cell_1.x) % 5) == 0) && ((int(cell_1.y) % 5) == 0)))
    {
        discard_fragment();
    }
    Surface_ it_2 = Surface_ { engine.block1->tint_, 0.5f, 0.0f };
    it_2.roughness_ = clamp(point_0.uv_.x, 0.2f, 0.9f);
    it_2.color_.y = stripes_(engine, (point_0.uv_ * 9.0f));
    it_2.color_.z = (float(steps_(engine, (point_0.uv_.y * 10.0f))) / 10.0f);
    float3 place_3 = point_0.world_;
    place_3.y = (place_3.y - 1.0f);
    place_3 = (place_3 + (float3(engine.block1->shift_) * engine.block1->amount_));
    place_3 = (place_3 * float3(engine.block1->size_, 1.0f));
    place_3 = (place_3 / 2.0f);
    float3 turned_4 = cross(normalize(place_3), reflect(place_3, float3(0.6f, 0.8f, 0.0f)));
    float3 wave_5 = float3(cos(place_3.x), sqrt(abs(place_3.y)), exp((-abs(place_3.z))));
    bool isOdd_6 = ((!((int((cell_1.x + cell_1.y)) % 2) == 0)) || (point_0.uv_.x > 0.95f));
    float3 mixed_7 = (isOdd_6 ? wave_5 : fract((turned_4 + float3(0.37f))));
    float rest_8 = fmod(place_3.x, 0.7f);
    int row_9 = (max(int(cell_1.y), 3) - (min(int(cell_1.x), 9) * (-1)));
    it_2.color_ = (mix(it_2.color_, float4(mixed_7, 1.0f), (0.4f + (rest_8 * 0.1f))) * (((row_9 >= 12) || (row_9 <= 4)) ? 1.0f : 0.8f));
    it_2.color_ = (it_2.color_ + ((float4(engine.block1->four_.xyz, engine.block1->four_.w) * engine.texture0.sample(engine.smooth, point_0.uv_).x) * float4(1.0f).xyzw.w));
    it_2.glow_ = ((isOdd_6 != (row_9 > 20)) ? 0.1f : (-0.02f));
    return it_2;
}
float4 pixel_(Engine engine, Point_ point_0)
{
    Surface_ it_1 = surface_(engine, point_0);
    float3 normal_2 = normalize(point_0.normal_);
    float3 view_3 = normalize((float3(engine.block0->eye_) - point_0.world_));
    float direct_4 = max(dot(normal_2, float3(engine.block0->sun_)), 0.0f);
    float3 half_5 = normalize((view_3 + float3(engine.block0->sun_)));
    float power_6 = (2.0f / max(((it_1.roughness_ * it_1.roughness_) * it_1.roughness_), 0.001f));
    float shine_7 = ((pow(max(dot(normal_2, half_5), 0.0f), power_6) * (1.0f - it_1.roughness_)) * direct_4);
    float4 light_8 = ((it_1.color_ * (0.25f + (0.75f * direct_4))) + float4((shine_7 + it_1.glow_)));
    float fog_9 = smoothstep(engine.block0->fogStart_, (engine.block0->fogStart_ * 3.0f), length((float3(engine.block0->eye_) - point_0.world_)));
    float4 seen_10 = mix(light_8, engine.block0->sky_, fog_9);
    return float4(pow(clamp(seen_10.xyz, float3(0.0f), float3(1.0f)), float3(0.4545f)), 1.0f);
}
vertex Point_ corner(uint index [[vertex_id]], constant Block0* block0 [[buffer(0)]], constant Block1* block1 [[buffer(1)]], sampler smooth [[sampler(0)]], texture2d<float> texture0 [[texture(0)]]) { return corner_(Engine { block0, block1, smooth, texture0 }, int(index)); }
fragment float4 pixel(Point_ point [[stage_in]], constant Block0* block0 [[buffer(0)]], constant Block1* block1 [[buffer(1)]], sampler smooth [[sampler(0)]], texture2d<float> texture0 [[texture(0)]]) { return pixel_(Engine { block0, block1, smooth, texture0 }, point); }
