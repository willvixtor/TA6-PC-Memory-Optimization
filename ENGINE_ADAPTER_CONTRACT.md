# Engine adapter contract

The engine adapter is the only layer allowed to mutate game resources. It should implement:

- `ReadTelemetry()`: return per-adapter/per-node local and non-local budget/usage.
- `EnumerateResources()`: provide metadata for candidate cache/streaming resources.
- `ApplyDecision()`: stop speculative prefetch, trim eligible caches, request mip changes and defer optional uploads.
- `ScheduleMakeResident()`: enqueue residency and provide fence completion to consuming queues.
- `ScheduleEviction()`: verify all queue last-use fences before eviction/destruction.
- `RecoverDevice()`: rebuild device-owned resources after device loss.
- `EmitTelemetry()`: persist metrics and reasons for each action.

Never let the policy layer directly free arbitrary engine memory. It does not know the engine's ownership graph or command-list references.
