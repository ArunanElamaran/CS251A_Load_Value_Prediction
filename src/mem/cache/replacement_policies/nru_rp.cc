/**
 * Copyright (c) 2018-2020 Inria
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met: redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer;
 * redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution;
 * neither the name of the copyright holders nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "mem/cache/replacement_policies/nru_rp.hh"

#include <cassert>
#include <memory>

#include "base/logging.hh" // For fatal_if
#include "params/NRURP.hh"

namespace gem5
{

namespace replacement_policy
{

NRU::NRU(const Params &p)
  : Base(p)
{
}

void
NRU::invalidate(const std::shared_ptr<ReplacementData>& replacement_data)
{
    std::shared_ptr<NRUReplData> casted_replacement_data =
        std::static_pointer_cast<NRUReplData>(replacement_data);

    // Invalidate entry.
    casted_replacement_data->nru_bit = true;
}

void
NRU::touch(const std::shared_ptr<ReplacementData>& replacement_data) const
{
    std::shared_ptr<NRUReplData> casted_replacement_data =
        std::static_pointer_cast<NRUReplData>(replacement_data);

    // Update corresponding entry to false (recently used).
    casted_replacement_data->nru_bit = false;
}

void
NRU::reset(const std::shared_ptr<ReplacementData>& replacement_data) const
{
    std::shared_ptr<NRUReplData> casted_replacement_data =
        std::static_pointer_cast<NRUReplData>(replacement_data);

    casted_replacement_data->nru_bit = false;
}

ReplaceableEntry*
NRU::getVictim(const ReplacementCandidates& candidates) const
{
    // There must be at least one replacement candidate
    assert(candidates.size() > 0);

    // Use first candidate as dummy victim.
    ReplaceableEntry* victim = candidates[0];

    bool found;
    found = false;
    // Visit all candidates to find victim
    for (const auto& candidate : candidates) {
        std::shared_ptr<NRUReplData> candidate_replacement_data = std::static_pointer_cast<NRUReplData>(candidate->replacementData);
        if (candidate_replacement_data->nru_bit == true) {
            victim = candidate;
            found = true;
            break;
        }
    }

    // each candidate had an nru_bit value of 0 (false)!
    if (found == false) {
        for (const auto& candidate : candidates) {
            // update each candidate's nru_bit to true
            std::static_pointer_cast<NRUReplData>(candidate->replacementData)->nru_bit = true;
        }
        victim = candidates[0];
    }

    return victim;
}

std::shared_ptr<ReplacementData>
NRU::instantiateEntry()
{
    return std::shared_ptr<ReplacementData>(new NRUReplData());
}

} // namespace replacement_policy
} // namespace gem5
