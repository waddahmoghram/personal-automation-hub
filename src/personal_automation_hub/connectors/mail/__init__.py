"""Mail connector: search, read, and draft mail over IMAP; send over SMTP with approval.

Setup per provider, the tools, events, services, and design tradeoffs are in docs/connectors/mail.md.
"""

from __future__ import annotations

from personal_automation_hub.connectors.mail.accounts import parse_settings
from personal_automation_hub.connectors.mail.checks import doctor
from personal_automation_hub.connectors.mail.cli import add_cli
from personal_automation_hub.connectors.mail.service import NAME, MailService
from personal_automation_hub.connectors.mail.tools import build_tools
from personal_automation_hub.context import AppContext
from personal_automation_hub.tools import ToolRegistry

__all__ = ["NAME", "add_cli", "doctor", "register"]


def register(ctx: AppContext, registry: ToolRegistry) -> None:
    """Add the tools, provide ``mail.drafts`` and ``mail.sender``, and schedule ``mail.poll``.

    Only parses configuration: secrets are resolved and servers contacted when a tool or job runs.
    The poll job is scheduled only when some account watches a mailbox.
    """
    settings = parse_settings(ctx.connector_config(NAME))
    service = MailService(ctx, settings)
    for tool in build_tools(service):
        registry.add(tool)
    ctx.provide("mail.drafts", service)
    ctx.provide("mail.sender", service)
    if any(account.watch for account in settings.accounts.values()):
        ctx.scheduler.add("mail.poll", settings.poll_interval_seconds, service.poll)
