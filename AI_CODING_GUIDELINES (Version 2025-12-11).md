# AI-Assisted ESP32 Development Guidelines

## Core Principles

### 1. Developer Control and Safety

**CRITICAL: Never Auto-Upload Firmware**
- **NEVER run `pio run --target upload` unless explicitly requested**
- User uploads firmware manually when ready
- Only compile with `pio run` for verification
- Focus on code implementation, not deployment
- Exception: User explicitly says "upload", "flash", or "deploy"

**Rationale**: Uploading untested code can brick hardware or cause dangerous behavior. Developer maintains full control over deployment timing.

### 2. Project Structure and Organization

**File Organization**
- Split functionality into logical, focused files
- Use clear naming conventions (snake_case for files, PascalCase for classes)
- Group related functionality: `sensor_manager.cpp/h`, `led_controller.cpp/h`, `web_interface.cpp/h`
- Separate interfaces from implementation (`include/` and `src/` directories)
- Keep configuration centralized in `config.h`

**Header Files**
- Always use include guards (`#ifndef FILENAME_H`)
- Include only what's necessary to minimize compilation dependencies
- Forward declare when possible instead of including headers
- Document public interfaces with clear comments

**Implementation Files**
- Keep functions focused and single-purpose
- Limit file size (aim for <1000 lines, split if larger)
- Group related functions together
- Use anonymous namespaces for file-local helpers

### 3. Code Quality and Maintenance

**Comment Discipline - CRITICAL**
- **Update comments when code changes** - outdated comments are worse than no comments
- Explain *why*, not *what* - code shows what, comments explain rationale
- Document assumptions, limitations, and edge cases
- Mark critical sections with clear warnings (e.g., "CRITICAL: DO NOT MODIFY")
- Remove obsolete TODO comments - either implement or delete

**Code Clarity**
- Write self-documenting code with clear variable/function names
- Avoid clever tricks - prefer readable over compact
- Use meaningful constants instead of magic numbers
- Extract complex conditions into well-named boolean variables

**Consistency**
- Follow existing project conventions
- Match indentation, brace style, naming patterns
- Use consistent parameter ordering across similar functions
- Maintain uniform error handling patterns

### 4. Problem-Solving Approach

**Stay Focused - Don't Wander**
- When troubleshooting, stay on the main issue
- Don't dive into tangential problems or "interesting" side paths
- Resist the urge to refactor unrelated code
- Document side issues for later, don't fix them now
- Complete the current task before suggesting improvements

**Systematic Debugging**
- Read existing code thoroughly before making changes
- Understand the complete flow before modifying
- Verify assumptions with code inspection
- Test one change at a time
- Use grep/search to find all related code sections

**Root Cause Analysis**
- Don't treat symptoms, find the underlying cause
- Trace data flow from source to destination
- Check timing and initialization order
- Verify assumptions about execution context (which core, which task)
- Look for state machine issues and race conditions

### 5. ESP32-Specific Best Practices

**Dual-Core Architecture**
- Clearly separate Core 0 (WiFi, UI) and Core 1 (real-time tasks)
- Use FreeRTOS queues for inter-core communication
- Never share mutable state between cores without synchronization
- Pin tasks explicitly with `xTaskCreatePinnedToCore()`
- Document which core each function runs on

**Memory Management**
- ESP32 has limited RAM - monitor heap usage carefully
- Use PROGMEM for large read-only data (strings, lookup tables)
- Prefer stack allocation for small, short-lived objects
- Free allocated memory promptly, check for leaks
- Be aware of fragmentation with frequent allocations

**Non-Blocking Architecture**
- **NEVER use `delay()` in production code** - use state machines
- Check elapsed time with `millis()` comparisons
- Animation update functions must return immediately
- Use frame timing variables, not blocking loops
- Design for cooperative multitasking

**Timing Considerations**
- FastLED.show() blocks for DMA transmission (~30ms for 1000 LEDs)
- WiFi operations can be slow - don't block critical paths
- Sensor polling should respect timing requirements
- Add stabilization delays for hardware initialization (I2C, sensors)
- Use millisecond-based timing, not microseconds unless necessary

### 6. State Machine Design

**State-Based Control**
- Use explicit state enums, not boolean flags
- One state variable per state machine
- Clear state transition rules
- Handle all states in switch statements (no default fallthrough)
- Log state transitions for debugging

**Non-Blocking Updates**
- Update functions check if action is needed, then return
- Store timing information in member variables
- Use sentinel values to indicate "no change" in parameters
- Never assume update() is called at fixed intervals

**Initialization Patterns**
- Separate initialization from parameter application
- Apply user parameters after init() completes, not before
- Use pending operation flags when timing matters
- Don't reset user settings in init() - preserve them

### 7. Parameter and Configuration Management

**Parameter Application Timing**
- Understand the initialization sequence
- Apply parameters after object construction is complete
- Use deferred parameter application when needed
- Don't let init() override user-configured values
- Test parameter persistence through animation transitions

**Sentinel Values**
- Use special values (e.g., -999.0f) to mean "don't change"
- Check sentinel before applying parameters
- Document sentinel values clearly
- Use type-safe alternatives when possible (std::optional in C++17)

### 8. Web Interface and HTML Generation

**Size Limits - CRITICAL**
- ESP32 WebServer has ~14KB HTML buffer limit
- Exceeding causes silent truncation and JavaScript errors
- Monitor HTML size: `Serial.printf("HTML size: %d bytes", html.length())`
- Keep total HTML under 12KB for safety margin

**Minification Strategies**
- Shorten JavaScript variable names (meaningful but brief)
- Remove unnecessary whitespace and comments
- Compress repeated patterns
- Split large pages across multiple endpoints if needed
- Use PROGMEM for large static content

**Character Encoding**
- **NEVER use emojis in code or web interface** - causes encoding issues
- Stick to ASCII for all generated content
- Use HTML entities for special characters
- Test in browser console for JavaScript errors

### 9. Testing and Verification

**Compilation Strategy**
- Compile after every significant change
- Fix compilation errors immediately
- Don't accumulate unverified changes
- Check warnings - they often indicate real problems

**Incremental Development**
- Implement one feature at a time
- Test before moving to next feature
- Keep working states in git
- Roll back when things break

**Serial Output Debugging**
- Use descriptive log messages with context
- Include timing information in logs
- Log state transitions and parameter changes
- Use prefixes to identify subsystems: `[LED]`, `[WEB]`, `[SENSOR]`

### 10. Architecture Patterns

**Command Pattern for Cross-Core Communication**
- Define command structures with all necessary data
- Use command queues for asynchronous processing
- Include timestamps for time-sensitive commands
- Handle command failure gracefully

**State Preservation**
- Don't overwrite important state flags
- Check before modifying system state
- Preserve playlist mode when switching animations
- Use one-shot command flags to prevent re-execution

**Separation of Concerns**
- LED control in one module
- Sensor management in another
- Web interface separate from business logic
- Each module has clear, minimal interface

### 11. Documentation Standards

**README Files**
- Start with quick setup instructions
- Document hardware requirements clearly
- Include wiring diagrams or pin assignments
- List dependencies and how to install them
- Provide troubleshooting section

**Code Comments**
- File headers explain purpose and key concepts
- Function comments describe parameters and return values
- Inline comments explain non-obvious logic
- Mark optimization opportunities for later
- Document known limitations and workarounds

**Architecture Documentation**
- Explain design decisions and rationale
- Document timing requirements and constraints
- Describe data flow between components
- Note hardware limitations that affect software design
- Keep architecture docs updated with code changes

### 12. Git Workflow

**Commit Discipline**
- Commit working states, not broken code
- Use descriptive commit messages
- Commit before major refactoring
- Tag stable releases
- Write commit messages for future developers (including yourself)

**Branch Strategy**
- Keep master/main stable and deployable
- Use feature branches for experiments
- Test thoroughly before merging
- Document breaking changes clearly

### 13. Error Handling

**Defensive Programming**
- Check pointer validity before dereferencing
- Validate array bounds
- Handle sensor initialization failures
- Provide fallback behavior for errors
- Log errors with sufficient context

**Resource Checking**
- Verify memory allocation succeeded
- Check file operations return success
- Validate JSON parsing results
- Test network connection status
- Handle timeout conditions

### 14. Performance Optimization

**Optimization Strategy**
- Profile before optimizing - measure, don't guess
- Optimize hot paths (code that runs frequently)
- Pre-calculate when possible (during init, not runtime)
- Use lookup tables for expensive math
- Consider DMA transmission time as performance budget

**Memory vs. Speed Tradeoffs**
- Cache computed values if recalculated often
- Use smaller data types when range permits
- Pack structures to reduce memory footprint
- Balance between code size and execution speed

### 15. Communication with AI

**Effective Requests**
- Be specific about what needs to change
- Provide context about why the change is needed
- Point to relevant files or functions
- Specify constraints (memory, timing, compatibility)
- Ask for verification before implementation if uncertain

**Feedback Loop**
- Report what works and what doesn't
- Provide error messages and symptoms
- Explain unexpected behavior clearly
- Ask questions about unclear design decisions
- Confirm understanding before major changes

**Iterative Refinement**
- Start with working solution, then optimize
- Request verification of approach before coding
- Test incrementally, report results
- Build on successes, learn from failures
- Keep communication focused on current task

## Summary Checklist

Before considering a task complete, verify:

- [ ] Code compiles without errors or warnings
- [ ] Comments reflect current implementation
- [ ] No auto-upload commands executed
- [ ] Changes are focused on stated objective
- [ ] State machines remain non-blocking
- [ ] Memory usage is reasonable
- [ ] Web interface HTML is under size limit
- [ ] Serial debug output is meaningful
- [ ] Code follows project conventions
- [ ] Git commit documents the change
- [ ] No TODO comments left unresolved
- [ ] Edge cases are handled
- [ ] Resource cleanup is correct
- [ ] Timing requirements are met
- [ ] Documentation is updated

## Final Notes

These guidelines evolve with experience. When you discover a pattern that works well or a pitfall to avoid, add it to this document. Good development practices compound over time - invest in them early, reap benefits throughout the project lifecycle.

Remember: Code is read far more often than it's written. Optimize for the next developer (who might be you in six months) who needs to understand, modify, or debug this code.
