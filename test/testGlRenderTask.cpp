/*
 * Copyright (c) 2026 ThorVG project. All rights reserved.

 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "catch.hpp"
#include "../src/renderer/gpu_engine/gl/tvgGlRenderPass.h"
#include "../src/renderer/gpu_engine/gl/tvgGlRenderTask.h"
#include "../src/renderer/gpu_engine/gl/tvgGlStencilCoverBatch.h"

TEST_CASE("GL stencil cover batch appends disjoint geometry bounds", "[tvgGlEngine]")
{
    GlRenderPass pass(nullptr);
    GlStencilCoverBatch batch;

    batch.draw(&pass, new GlRenderTask(nullptr), new GlRenderTask(nullptr), GlStencilMode::FillNonZero, {{0, 0}, {10, 10}});
    auto first = pass.lastTask();
    REQUIRE(first);

    batch.draw(&pass, new GlRenderTask(nullptr), new GlRenderTask(nullptr), GlStencilMode::FillNonZero, {{12, 0}, {22, 10}});
    REQUIRE(pass.lastTask() == first);

    batch.draw(&pass, new GlRenderTask(nullptr), new GlRenderTask(nullptr), GlStencilMode::FillNonZero, {{8, 0}, {18, 10}});
    auto second = pass.lastTask();
    REQUIRE(second != first);

    batch.draw(&pass, new GlRenderTask(nullptr), new GlRenderTask(nullptr), GlStencilMode::FillEvenOdd, {{24, 0}, {34, 10}});
    REQUIRE(pass.lastTask() != second);
}

TEST_CASE("GL stencil cover viewport clips geometry bounds to current view bounds", "[tvgGlEngine]")
{
    auto viewport = glStencilCoverViewport({{0, 0}, {1280, 1280}}, {{128, 128}, {256, 256}}, {{100, 100}, {300, 300}});

    REQUIRE(viewport == RenderRegion{{128, 1024}, {256, 1152}});

    viewport = glStencilCoverViewport({{0, 0}, {1280, 1280}}, {{128, 128}, {256, 256}}, {{0, 0}, {10, 10}});
    REQUIRE(viewport == RenderRegion{{128, 1152}, {128, 1152}});
}
