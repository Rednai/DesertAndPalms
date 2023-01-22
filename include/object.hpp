#pragma once

class Object {
public:
    virtual ~Object() {}

    virtual bool Initialize() = 0;
    virtual void Render() = 0;
    virtual void Cleanup() = 0;
};