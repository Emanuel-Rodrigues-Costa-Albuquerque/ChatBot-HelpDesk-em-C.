#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_QTD 100
#define MAX_LEN 1024

typedef struct {
    char pergunta[MAX_LEN];
    char resposta[MAX_LEN];
} Conhecimento;

Conhecimento base[MAX_QTD];
int qtd = 0;


typedef struct {
    char perguntas[1000][MAX_LEN];
    int count;
} LogUsuario;

LogUsuario logUsuario = {.count = 0};


GtkWidget *janela_respostas = NULL;
GtkWidget *vbox_respostas = NULL;
GtkWidget *scroll_respostas = NULL;


void removerAcentos(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower((unsigned char)str[i]);
}


int carregarConhecimento(const char *arquivo, Conhecimento base[]) {
    FILE *f = fopen(arquivo, "r");
    if (!f) return 0;

    char linha[MAX_LEN];
    int count = 0;
    char *atual = NULL;

    while (fgets(linha, sizeof(linha), f)) {
        linha[strcspn(linha, "\r\n")] = 0;
        if (strcasecmp(linha, "[PERGUNTA]") == 0) {
            fgets(linha, sizeof(linha), f);
            linha[strcspn(linha, "\r\n")] = 0;
            strncpy(base[count].pergunta, linha, MAX_LEN);
            removerAcentos(base[count].pergunta);
            atual = "PERGUNTA";
        } else if (strcasecmp(linha, "[RESPOSTA]") == 0 && atual) {
            fgets(linha, sizeof(linha), f);
            linha[strcspn(linha, "\r\n")] = 0;
            strncpy(base[count].resposta, linha, MAX_LEN);
            removerAcentos(base[count].resposta);
            count++;
            atual = NULL;
        }
    }
    fclose(f);
    return count;
}


void salvarLogPergunta(const char *arquivo, const char *pergunta) {
    FILE *f = fopen(arquivo, "a");
    if (!f) return;

    char id[10];
    for (int i = 0; i < 9; i++) id[i] = '0' + rand() % 10;
    id[9] = '\0';

    fprintf(f, "ID: %s - %s\n", id, pergunta);
    fclose(f);
}


void adicionar_resposta(const char *resposta) {
    if (!janela_respostas) return;

    GtkWidget *label = gtk_label_new(resposta);
    gtk_label_set_wrap(GTK_LABEL(label), TRUE);
    gtk_box_append(GTK_BOX(vbox_respostas), label);

    GtkWidget *sep = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_append(GTK_BOX(vbox_respostas), sep);

    
    GtkAdjustment *adj = gtk_scrollable_get_vadjustment(GTK_SCROLLABLE(scroll_respostas));
    gtk_adjustment_set_value(adj, gtk_adjustment_get_upper(adj) - gtk_adjustment_get_page_size(adj));
}


static void on_button_clicked(GtkButton *button, gpointer user_data) {
    const char *resposta = (const char *)user_data;

    
    if (!janela_respostas) {
        janela_respostas = gtk_window_new();
        gtk_window_set_title(GTK_WINDOW(janela_respostas), "Respostas do Chatbot");
        gtk_window_set_default_size(GTK_WINDOW(janela_respostas), 400, 300);

        scroll_respostas = gtk_scrolled_window_new();
        gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scroll_respostas),
                                       GTK_POLICY_AUTOMATIC,
                                       GTK_POLICY_AUTOMATIC);

        vbox_respostas = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
        gtk_widget_set_margin_top(vbox_respostas, 10);
        gtk_widget_set_margin_bottom(vbox_respostas, 10);
        gtk_widget_set_margin_start(vbox_respostas, 10);
        gtk_widget_set_margin_end(vbox_respostas, 10);
        gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll_respostas), vbox_respostas);
        gtk_window_set_child(GTK_WINDOW(janela_respostas), scroll_respostas);
    }

    adicionar_resposta(resposta);
    gtk_window_present(GTK_WINDOW(janela_respostas));
}


static void on_enviar(GtkButton *button, gpointer user_data) {
    GtkWidget **widgets = (GtkWidget **)user_data;
    GtkEntry *entry = GTK_ENTRY(widgets[0]);
    GtkWidget *vbox = widgets[1];

    const char *texto = gtk_editable_get_text(GTK_EDITABLE(entry));
    if (strlen(texto) == 0) return;

    strncpy(logUsuario.perguntas[logUsuario.count++], texto, MAX_LEN);
    salvarLogPergunta("log_usuario.txt", texto);

    char msg[MAX_LEN+20];
    snprintf(msg, sizeof(msg), "Você: %s", texto);
    GtkWidget *labelPerg = gtk_label_new(msg);
    gtk_label_set_wrap(GTK_LABEL(labelPerg), TRUE);
    gtk_box_append(GTK_BOX(vbox), labelPerg);

    gtk_editable_set_text(GTK_EDITABLE(entry), "");
}


static void aplicar_css(void) {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_string(provider,
        "window { background-color: #1e1e2e; color: white; }"
        "button { background: #3a3a5e; color: white; border-radius: 6px; padding: 6px; }"
        "entry { background: #2b2b3d; color: white; border-radius: 4px; padding: 4px; }"
        "label { color: #eeeeee; font-size: 14px; }"
    );
    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(provider),
        GTK_STYLE_PROVIDER_PRIORITY_USER
    );
    g_object_unref(provider);
}


static void activate(GtkApplication *app, gpointer user_data) {
    aplicar_css();

    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "ChatBot Help Desk");
    gtk_window_set_default_size(GTK_WINDOW(window), 500, 500);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_widget_set_margin_top(vbox, 10);
    gtk_widget_set_margin_bottom(vbox, 10);
    gtk_widget_set_margin_start(vbox, 10);
    gtk_widget_set_margin_end(vbox, 10);
    gtk_window_set_child(GTK_WINDOW(window), vbox);

    GtkWidget *label = gtk_label_new("Perguntas do Knowledge:");
    gtk_box_append(GTK_BOX(vbox), label);

    for (int i = 0; i < qtd; i++) {
        GtkWidget *btn = gtk_button_new_with_label(base[i].pergunta);
        gtk_box_append(GTK_BOX(vbox), btn);

        char *resposta_dup = g_strdup(base[i].resposta);
        g_signal_connect(btn, "clicked", G_CALLBACK(on_button_clicked), resposta_dup);
    }

    GtkWidget *entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "Digite algo para o bot...");
    gtk_box_append(GTK_BOX(vbox), entry);

    GtkWidget *btnEnviar = gtk_button_new_with_label("Enviar");
    gtk_box_append(GTK_BOX(vbox), btnEnviar);

    GtkWidget **widgets = g_new(GtkWidget*, 2);
    widgets[0] = entry;
    widgets[1] = vbox;
    g_signal_connect(btnEnviar, "clicked", G_CALLBACK(on_enviar), widgets);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[]) {
    srand(time(NULL)); 

    qtd = carregarConhecimento("knowledge.txt", base);

    GtkApplication *app = gtk_application_new("com.chatbot.gui", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);

    g_object_unref(app);
    return status;
}
