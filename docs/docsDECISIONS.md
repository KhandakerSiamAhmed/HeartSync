\# Architectural Decisions Log



\## ADR-002: Migration from Firebase to Supabase Database Tier



\### Context

We required an accessible backend that facilitates real-time payload synchronizations, raw asset storage, and direct relational table hooks without vendor lock-in dependencies or high processing costs.



\### Decision

We are switching the cloud backend integration to \*\*Supabase\*\*.



\### Consequences

\* Database structures transition from JSON trees to explicit SQL schemes (`messages` table tracking foreign relations).

\* Device firmware will utilize WebSockets to tap into Supabase Realtime publication streams or issue optimized REST API HTTP calls with bearer tokens via `HTTPClient`.

\* Asset downloads will pull straight from public storage bucket paths managed inside Supabase Storage policies.

