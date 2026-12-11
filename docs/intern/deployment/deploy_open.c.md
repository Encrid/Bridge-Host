# src/deployment/deploy_open.c

This file opens a deployment for an embedding host: `docs/extern/deployment/bridge_host_deployment.h.md`.

`take` runs the steps of `docs/intern/deployment/deploy.c.md`. `make_view` then copies the world of the `deployment_t`, as `make_world` of `bridge-host` does.
It sets the ABI, points at the backends, at the phases, at the pairs of `order.before` and at the ranges, and fills the view.

## Functions

| Function | Result |
| --- | --- |
| `make_view` | Nothing. It fills `world` and `view`. |
| `take` | True if the deployment is taken. It frees `copies` when the read stops it. |
| `deploy_open` | The deployment, or a null pointer. |
| `deploy_get` | The view of the deployment. |
| `deploy_close` | Nothing. It frees the deployment. |
