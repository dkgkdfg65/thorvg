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

#include "tvgGlRenderPass.h"
#include "tvgGlRenderTask.h"
#include "tvgGlStencilCoverBatch.h"

void GlStencilCoverBatch::clear()
{
    pass = nullptr;
    task = nullptr;
    mode = GlStencilMode::None;
    bounds.clear();
    mergeable = false;
}


void GlStencilCoverBatch::draw(GlRenderPass* pass, GlRenderTask* stencil, GlRenderTask* cover, GlStencilMode mode, const RenderRegion& bounds)
{
    if (!stencil || !cover) return;

    if (appendable(pass, mode, bounds)) {
        append(stencil, cover, bounds);
        return;
    }

    emitSingle(pass, stencil, cover, mode, bounds);
}


bool GlStencilCoverBatch::appendable(const GlRenderPass* pass, GlStencilMode mode, const RenderRegion& bounds) const
{
    if (!mergeable) return false;
    if (this->pass != pass) return false;
    if (pass->lastTask() != task) return false;
    if (this->mode != mode) return false;
    if (bounds.invalid()) return false;

    ARRAY_FOREACH(p, this->bounds) {
        if ((*p).intersected(bounds)) return false;
    }

    return true;
}


void GlStencilCoverBatch::emitSingle(GlRenderPass* pass, GlRenderTask* stencil, GlRenderTask* cover, GlStencilMode mode, const RenderRegion& bounds)
{
    auto task = new GlStencilCoverTask(stencil, cover, mode);
    pass->addRenderTask(task);

    this->pass = pass;
    this->task = task;
    this->mode = mode;
    this->bounds.clear();
    mergeable = bounds.valid();
    if (mergeable) this->bounds.push(bounds);
}


void GlStencilCoverBatch::append(GlRenderTask* stencil, GlRenderTask* cover, const RenderRegion& bounds)
{
    task->append(stencil, cover);
    this->bounds.push(bounds);
}
