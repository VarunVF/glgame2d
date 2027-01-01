#pragma once

#include <bitset>
#include <cstddef>


namespace glgame2d {


template <std::size_t N>
class ButtonState
{
public:
    ButtonState()
        : m_OldFrame(), m_NewFrame(),
        m_PendingPressed(), m_PendingReleased() {}
    
    // Refresh with new input state
    void refresh(const std::bitset<N>& held)
    {
        m_OldFrame = m_NewFrame;
        m_NewFrame = held;

        m_PendingPressed  |= ~m_OldFrame &  m_NewFrame;
        m_PendingReleased |=  m_OldFrame & ~m_NewFrame;
    }

    // Since the last frame: for update()
    bool isJustPressed(std::size_t index) const
    {
        return !m_OldFrame[index] && m_NewFrame[index];
    }

    // Since the last fixed step: for fixedUpdate()
    bool isJustPressedInStep(std::size_t index) const
    {
        return m_PendingPressed[index];
    }

    // Since the last frame: for update()
    bool isJustReleased(std::size_t index) const
    {
        return m_OldFrame[index] && !m_NewFrame[index];
    }

    // Since the last fixed step: for fixedUpdate()
    bool isJustReleasedInStep(std::size_t index) const
    {
        return m_PendingReleased[index];
    }

    // Held this frame
    bool isHeld(std::size_t index) const
    {
        return m_NewFrame[index];
    }

    // Clear the pending pressed / released flags
    void clearPending()
    {
        m_PendingPressed.reset();
        m_PendingReleased.reset();
    }

private:
    std::bitset<N> m_OldFrame, m_NewFrame;
    std::bitset<N> m_PendingPressed, m_PendingReleased;
};


} // namespace glgame2d
