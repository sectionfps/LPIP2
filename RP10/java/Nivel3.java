// Antecipar falhas de I/O e gerenciar estados inexistentes

import java.io.*;
import java.nio.file.*;
import org.json.JSONObject;      // biblioteca org.json
import org.json.JSONArray;

// DEPENDÊNCIA: adicione ao seu projeto a biblioteca org.json
// Maven: <dependency>
//          <groupId>org.json</groupId>
//          <artifactId>json</artifactId>
//          <version>20240303</version>
//        </dependency>
// Ou baixe o .jar em: https://mvnrepository.com/artifact/org.json/json

public class Nivel3 {

    static final String ARQUIVO = "dados_financeiros.json";

    public static void main(String[] args) {

        // --- Passo 1 e 2: Tentativa de leitura de arquivo inexistente ---
        // Se o arquivo não existir, Java lança NoSuchFileException (subtipo de IOException).
        // --- Passo 3: Captura específica + lógica de fallback ---

        System.out.println("=== Sistema Financeiro — Sorveteria do Dener ===\n");

        try {
            System.out.println("Tentando abrir '" + ARQUIVO + "'...");

            // Files.readString() lê o arquivo inteiro como String de uma vez
            String conteudo = Files.readString(Path.of(ARQUIVO));
            JSONObject dados = new JSONObject(conteudo);

            System.out.println("Dados carregados com sucesso:");
            // toString(4) formata com indentação de 4 espaços, igual ao json.dumps indent=4
            System.out.println(dados.toString(4));

        } catch (NoSuchFileException e) {
            // Fallback: arquivo não existe → alerta + criação automática com cabeçalho
            // Equivalente ao FileNotFoundError do Python
            System.out.println("[ALERTA DE SISTEMA] Arquivo '" + ARQUIVO + "' não encontrado.");
            System.out.println("Iniciando rotina de fallback: criando arquivo com cabeçalho padrão...\n");

            JSONObject cabecalho = new JSONObject();
            cabecalho.put("sistema", "Sorveteria do Dener");
            cabecalho.put("versao", "1.0");
            cabecalho.put("descricao", "Arquivo de dados financeiros gerado automaticamente pelo sistema.");
            cabecalho.put("registros", new JSONArray());

            // StandardOpenOption.APPEND cria o arquivo se não existir, sem sobrescrever se existir
            // Equivalente ao modo "a" do Python
            try (BufferedWriter writer = Files.newBufferedWriter(
                    Path.of(ARQUIVO),
                    StandardOpenOption.CREATE,
                    StandardOpenOption.APPEND)) {

                writer.write(cabecalho.toString(4));
                System.out.println("Arquivo '" + ARQUIVO + "' criado com sucesso com cabeçalho padrão.");
                System.out.println("Execute o programa novamente para carregar os dados.");

            } catch (IOException ioEx) {
                System.out.println("[ERRO] Não foi possível criar o arquivo: " + ioEx.getMessage());
            }

        } catch (org.json.JSONException e) {
            // Equivalente ao json.JSONDecodeError do Python
            System.out.println("[ERRO] O arquivo '" + ARQUIVO + "' existe mas está corrompido ou mal formatado.");

        } catch (IOException e) {
            System.out.println("[ERRO] Falha inesperada de I/O: " + e.getMessage());

        } finally {
            System.out.println("\nRotina de leitura finalizada, recursos liberados.");
        }
    }
}
